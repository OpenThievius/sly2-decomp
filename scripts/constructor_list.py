#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""constructor_list.py [--write] [--check] - config/us/constructor_list.tsv, what each entry of retail's constructor list does.

  python3 scripts/constructor_list.py            print the table's summary
  python3 scripts/constructor_list.py --write    write config/us/constructor_list.tsv
  python3 scripts/constructor_list.py --check    fail when the committed table is stale (make check: constructor-list-check)

Retail's C runtime runs a list before `main` (`D_002C85C0`, src/data/sdk_2c49d4_2c8358.cpp): a count (210), then that many thunks, run from the last to the
first (RUN_CONSTRUCTOR_LIST, src/sdk/fun_0023b728.c). Each thunk is gcc 2.95's `__static_initialization_and_destruction_0(1, 0xFFFF)` of one source file: it
builds that file's global objects. A host calls `main` directly, so none of it runs unless the port runs the list; this table says what running each entry
does, from the committed call graph (config/us/calls.tsv) and the matched sources (src/):

  index        position in the list (1 to 210); run_order 1 is the entry that runs first (index 210)
  thunk        the list's function, and its address
  initializer  the static-initialization function the thunk calls ('' when the entry is generated, see kind)
  kind         slotheaps   only creates slot heaps (CreateSlotheapSwAlign, InitDl): no object with a vtable, safe to run as it is
               statics     also clears static buffers (memset, InitArena): still no vtable
               constructs  also calls constructors or builds globals (`constructs` names them)
               generated   no function in src/: the source's own C++ globals build the objects, so a host's own static initialisation runs it
               register    RegisterGlobalObject, the destructor table's entry
  constructs   the callees that are not slot-heap set-up, memset or BASIC_Destruct
  vtable       what stores a vtable in the entry's code: `direct` (the initializer assigns one: `.vt = D_...`), `via <function>` (a constructor does),
               `class <constructor>` (a mangled C++ constructor, __4GIFS: the compiler emits the store, so a typed class builds it),
               `no` (read from src/: a vtable stored in a function that src/ does not hold, or by a callee further down, is not seen)"""
import argparse
import csv
import os
import re
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
LIST_SOURCE = os.path.join(ROOT, 'src', 'data', 'sdk_2c49d4_2c8358.cpp')
OUTPUT = os.path.join(ROOT, 'config', 'us', 'constructor_list.tsv')
FIELDS = ['index', 'run_order', 'thunk', 'address', 'initializer', 'kind', 'constructs', 'vtable']
SLOTHEAP_SET_UP = ('CreateSlotheap', 'InitDl')
SET_UP = SLOTHEAP_SET_UP + ('memset', 'BASIC_Destruct', 'InitArena')
CPP_CONSTRUCTOR = re.compile(r'^__\d+[A-Z]')  # a mangled C++ constructor (__4GIFS): the compiler emits its vtable store
VTABLE_STORE = re.compile(r'(?:->|\.)\s*(?:vtable|vtbl|pvtbl|vt)\s*=')
# entries with no function in src/: written as the source's global brace initialisers and static objects (the file's own comment says so)
GENERATED = {'func_00201D58': 'src/sprbuf/SaveSprBuf_file.cpp: 0x2019F0 and 0x201D58 are the static initializer g++ generates for the file\'s globals'}


def read_list():
    with open(LIST_SOURCE, encoding='utf-8') as handle:
        text = handle.read()
    line = next(line for line in text.split('\n') if line.startswith('void *D_002C85C0['))
    names = re.findall(r'\(void \*\)(\w+)', line)
    return names[1:1 + int(re.search(r'\(void \*\)(\d+)', line).group(1))]


def read_symbols():
    by_name = {}
    for line in open(os.path.join(ROOT, 'config', 'matching', 'symbol_addrs.txt'), encoding='utf-8'):
        match = re.match(r'(\w+) = 0x([0-9A-Fa-f]+);', line)
        if match:
            by_name[match.group(1)] = int(match.group(2), 16)
    return by_name


def read_calls(address_names):
    calls = {}
    with open(os.path.join(ROOT, 'config', 'us', 'calls.tsv'), encoding='utf-8') as handle:
        for row in csv.DictReader(handle, delimiter='\t'):
            found = []
            for token in row['callees'].split():
                token = re.sub(r'x\d+$', '', token)
                if token.startswith('t') and (re.fullmatch(r't[0-9A-Fa-f]+', token) or token[1:].startswith(('func_', 'bevy_'))):
                    token = token[1:]
                found.append(address_names.get(int(token, 16), token) if re.fullmatch(r'[0-9A-Fa-f]+', token) else token)
            calls[row['caller']] = found
    return calls


def read_sources():
    """{function name: text of src/ file that holds it} from src/MANIFEST.tsv (the whole file when the function is inside one)."""
    held = {}
    with open(os.path.join(ROOT, 'src', 'MANIFEST.tsv'), encoding='utf-8') as handle:
        for row in csv.DictReader(handle, delimiter='\t'):
            held[row['name']] = row['whole_file'] or row['file']
    return held


def function_body(text, name):
    """The text of the definition of `name` in `text` (brace matched), or None."""
    match = re.search(rf'(?m)^[\w:\*&<> ,"]*\b{re.escape(name)}\s*\([^;{{]*\)\s*\{{', text)
    if not match:
        return None
    depth, index = 1, match.end()
    while depth and index < len(text):
        depth += (text[index] == '{') - (text[index] == '}')
        index += 1
    return text[match.start():index]


def stores_vtable(name, held, cache):
    path = held.get(name)
    if not path:
        return None
    if path not in cache:
        with open(os.path.join(ROOT, 'src', path), encoding='utf-8') as handle:
            cache[path] = handle.read()
    body = function_body(cache[path], name)
    return None if body is None else bool(VTABLE_STORE.search(body))


def build():
    entries = read_list()
    symbols = read_symbols()
    address_names = {}
    for name, address in symbols.items():
        address_names.setdefault(address, name)
    calls = read_calls(address_names)
    held, cache, rows = read_sources(), {}, []
    for index, thunk in enumerate(entries, 1):
        base = thunk[:-6] if thunk.endswith('_thunk') else thunk
        address = symbols.get(thunk) or symbols.get(base)
        callees = calls.get(thunk, [])
        initializer = callees[0] if callees else ''
        constructs = [name for name in calls.get(initializer, []) if not name.startswith(SET_UP)] if initializer else []
        others = [name for name in calls.get(initializer, []) if not name.startswith(SLOTHEAP_SET_UP)] if initializer else []
        if thunk in GENERATED:
            kind, initializer = 'generated', ''
        elif initializer == 'RegisterGlobalObject':
            kind = 'register'
        elif constructs or (initializer and initializer not in calls):
            kind = 'constructs'
        elif others:
            kind = 'statics'
        else:
            kind = 'slotheaps'
        vtable = 'no'
        if initializer and stores_vtable(initializer, held, cache):
            vtable = 'direct'
        else:
            via = [name for name in constructs if stores_vtable(name, held, cache)]
            classes = [name for name in constructs if CPP_CONSTRUCTOR.match(name)]
            if via:
                vtable = 'via ' + ','.join(via)
            elif classes:
                vtable = 'class ' + ','.join(classes)
        rows.append({'index': index, 'run_order': len(entries) - index + 1, 'thunk': thunk, 'address': f'0x{address:06X}' if address else '',
                     'initializer': initializer, 'kind': kind, 'constructs': ','.join(constructs), 'vtable': vtable})
    return rows


def render(rows):
    lines = ['\t'.join(FIELDS)] + ['\t'.join(str(row[field]) for field in FIELDS) for row in rows]
    return '\n'.join(lines) + '\n'


def main():
    parser = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    parser.add_argument('--write', action='store_true')
    parser.add_argument('--check', action='store_true')
    arguments = parser.parse_args()
    rows = build()
    text = render(rows)
    kinds = {}
    for row in rows:
        kinds[row['kind']] = kinds.get(row['kind'], 0) + 1
    print(f'{len(rows)} entries: ' + ', '.join(f'{count} {kind}' for kind, count in sorted(kinds.items())) +
          f'; {sum(row["vtable"] != "no" for row in rows)} store a vtable')
    if arguments.write:
        with open(OUTPUT, 'w', encoding='utf-8', newline='') as handle:
            handle.write(text)
        print(f'wrote {os.path.relpath(OUTPUT, ROOT)}')
    if arguments.check:
        current = open(OUTPUT, encoding='utf-8').read() if os.path.exists(OUTPUT) else ''
        if current != text:
            print('config/us/constructor_list.tsv is stale: run `python3 scripts/constructor_list.py --write`')
            return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
