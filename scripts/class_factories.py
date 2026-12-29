#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""class_factories.py [--write]: what each class-table factory does, for the host port (docs/PORTING.md "Class factories as real classes").

Retail's class table (D_002BAAE8, 199 records of five words: the table, the class id, the last id it covers, the size, the factory) gives PloNew a
factory per class. A host cannot run a factory that stores retail's vtable by hand into an object laid out with 4-byte pointers (func_00112970 for
FADE was the first stop), so each needs a host branch that places the real class. This lists, for every record, the factory's source, its shape
(`plain`: one __builtin_new and a few stores; `chain`: it calls constructors or helpers; `nosrc`: no source yet), the vtable it stores and how many
slots differ from the LO's own table (D_002D3540) and from the parent's, so the classes that need only a LOHOST_SLOTS wording are the ones with
few differences. Report only: reads src/ and the class table; changes nothing a build uses.

  python3 scripts/class_factories.py            print the table
  python3 scripts/class_factories.py --write    write config/us/class_factories.tsv
  python3 scripts/class_factories.py --check    fail when the file is stale"""
import glob
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tables  # noqa: E402

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
OUTPUT = os.path.join(ROOT, 'config', 'us', 'class_factories.tsv')
FIELDS = ['cid', 'last_cid', 'size', 'factory', 'source', 'shape', 'vtable', 'slots_differing_from_lo', 'differing_slots']


def manifest():
    return {row['name']: row['file'] for row in tables.read_tsv(os.path.join(ROOT, 'src', 'MANIFEST.tsv'))}


def records():
    found = {}
    for path in glob.glob(os.path.join(ROOT, 'src', 'data', 'new_100008_2b[ab]*.cpp')):
        with open(path, encoding='utf-8') as handle:
            text = handle.read()
        match = re.search(r'\[5\] = \{(.*?)\};', text, re.S)
        if not match:
            continue
        words = [word.strip().replace('(void *)', '').replace('(unsigned int)', '') for word in match.group(1).split(',')]
        if len(words) == 5:
            found[int(words[1], 0)] = (int(words[2], 0), int(words[3], 0), words[4])
    return found


def table(symbol):
    for path in glob.glob(os.path.join(ROOT, 'src', 'data', '*.cpp')):
        with open(path, encoding='utf-8') as handle:
            text = handle.read()
        match = re.search(r'void \*' + symbol + r'\[\d+\] = \{(.*?)\};', text, re.S)
        if match:
            words = [word.strip().replace('(void *)', '') for word in match.group(1).split(',')]
            return [words[index + 1] for index in range(0, len(words) - 1, 2)]
    return None


def current_name(address):
    """The name a global has now: the one config/names/own_renames.tsv gave it, else its address name."""
    renamed = {value: name for name, value in tables.renamed_globals().items()}
    return renamed.get(address, f'D_{address:08X}')


def build():
    names = manifest()
    base = table(current_name(0x2D3540))  # LO's own table
    rows = []
    for cid, (last, size, factory) in sorted(records().items()):
        path = names.get(factory)
        shape, vtable, differing = 'nosrc', '', []
        if path:
            with open(os.path.join(ROOT, 'src', path), encoding='utf-8') as handle:
                text = handle.read()
            text = re.sub(r'#ifndef __mips__.*?#endif', '', text, flags=re.S)  # a host branch is not retail's shape
            text = re.sub(r'#else.*?#endif', '', text, flags=re.S)
            stored = re.search(r'\b(g_vtable\w+|D_[0-9A-Fa-f]{8})\b', text)
            vtable = stored.group(1) if stored else ''
            calls = len(re.findall(r'\b[A-Za-z_]\w*\s*\(', text)) - len(re.findall(r'__builtin_new\s*\(', text)) - 1
            shape = 'plain' if calls <= 2 and stored else 'chain'
        slots = table(vtable) if vtable else None
        if slots and base:
            differing = [str(index) for index, (own, lo) in enumerate(zip(slots, base)) if own != lo]
        rows.append([str(cid), str(last), hex(size), factory, path or '', shape, vtable, str(len(differing)) if slots else '', ' '.join(differing)])
    return rows


def render(rows):
    return '\n'.join(['\t'.join(FIELDS)] + ['\t'.join(row) for row in rows]) + '\n'


def main(arguments):
    text = render(build())
    if '--write' in arguments:
        with open(OUTPUT, 'w', encoding='utf-8') as handle:
            handle.write(text)
        return 0
    if '--check' in arguments:
        with open(OUTPUT, encoding='utf-8') as handle:
            if handle.read() != text:
                print('config/us/class_factories.tsv is stale: python3 scripts/class_factories.py --write', file=sys.stderr)
                return 1
        return 0
    sys.stdout.write(text)
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
