#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""call_graph.py [--check]: the static call graph of the US executable, config/us/calls.tsv (the porting team's request of 2026-11-29).

One row per caller: every `jal` to a function and every `j` that leaves the function for another one (`t` before the address: a tail call or a
jump into a shared tail), with how many sites there are (`xN`). A caller's `jalr` sites (a call through a register: a virtual call, a
callback, a function pointer) have no static callee: their number is the `indirect` column, so a port knows which functions reach code
this table cannot name. Callees are hex addresses; names are in config/us/blockers.tsv, src/MANIFEST.tsv and the registry. Addresses and names only, read from the split of the executable like config/us/blockers.tsv; the
names are ours (config/matching/symbol_addrs.txt). With --check it exits 1 when the committed table is stale. Needs `make elf` first
(`build/splat`).

A port reads it to say which functions link without a blocker: a function and everything it calls, minus config/us/blockers.tsv."""
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
TABLE = os.path.join(ROOT, 'config', 'us', 'calls.tsv')
INSTRUCTION = re.compile(r'^\s*/\*[^*]*\*/\s+(\w[\w.]*)\s*(.*?)\s*(?:#.*)?$')
LABEL = re.compile(r'^\.?L[0-9A-F]+$|^\.L')


def build():
    sys.path.insert(0, os.path.join(ROOT, 'scripts', 'build'))
    sys.path.insert(0, os.path.join(ROOT, 'scripts'))
    from asm_units import read_units
    import tables
    os.chdir(ROOT)
    _, units = read_units('build/splat')
    by_name = {unit['name']: unit['address'] for unit in units}
    for name, address, comment in tables.symbol_entries(os.path.join(ROOT, 'config', 'matching', 'symbol_addrs.txt')):
        if tables.symbol_attribute(comment, 'type') == 'func':
            by_name.setdefault(name, address)
    rows = []
    for unit in units:
        sites = {}
        for line in unit['lines']:
            match = INSTRUCTION.match(line)
            if not match:
                continue
            mnemonic, operand = match.group(1), match.group(2).split(',')[-1].strip()
            if mnemonic == 'jalr':
                sites[('-', 'indirect')] = sites.get(('-', 'indirect'), 0) + 1
            elif mnemonic in ('jal', 'j') and operand and not LABEL.match(operand):
                callee = operand
                if callee == unit['name']:
                    continue
                kind = 'call' if mnemonic == 'jal' else 'tail'
                sites[(callee, kind)] = sites.get((callee, kind), 0) + 1
        for (callee, kind), count in sites.items():
            address = by_name.get(callee)
            rows.append((unit['address'], unit['name'], address if address is not None else -1, callee, kind, count))
    return sorted(rows, key=lambda row: (row[0], row[4], row[2], row[3]))


def render(rows):
    """One row per caller (a table of one row per edge is over 1 MB): its address and name, then its callees. A callee is its address in hex
    (no prefix), `xN` after it when there are N sites, a `t` before it for a tail jump, the name when it has no address in the split; the
    column `indirect` counts the caller's `jalr` sites."""
    callers = {}
    for caller_address, caller, callee_address, callee, kind, count in rows:
        entry = callers.setdefault((caller_address, caller), {'callees': [], 'indirect': 0})
        if kind == 'indirect':
            entry['indirect'] = count
            continue
        shown = callee if callee_address < 0 else f'{callee_address:X}'
        entry['callees'].append(('t' if kind == 'tail' else '') + shown + (f'x{count}' if count > 1 else ''))
    lines = ['caller_address\tcaller\tcallees\tindirect']
    for (caller_address, caller), entry in sorted(callers.items()):
        lines.append(f'{caller_address:#X}\t{caller}\t{" ".join(entry["callees"])}\t{entry["indirect"]}')
    return '\n'.join(lines) + '\n'


def main():
    rows = build()
    if not rows:  # without the split there is nothing to read: keep the committed table
        print('call_graph.py: no functions in build/splat: run `make elf` first')
        return 1
    text = render(rows)
    if '--check' in sys.argv:
        current = open(TABLE, encoding='utf-8').read() if os.path.exists(TABLE) else ''
        if current != text:
            print('config/us/calls.tsv is stale: run `python3 -I scripts/call_graph.py` after `make elf`')
            return 1
        print('call graph: up to date')
        return 0
    with open(TABLE, 'w', encoding='utf-8', newline='') as out:
        out.write(text)
    callers = len({row[0] for row in rows})
    unresolved = sum(1 for row in rows if row[2] < 0 and row[4] != 'indirect')
    print(f'{len(rows)} call edges from {callers} functions: config/us/calls.tsv ({unresolved} to a name outside the split: other symbols or labels)')
    return 0


if __name__ == '__main__':
    sys.exit(main())
