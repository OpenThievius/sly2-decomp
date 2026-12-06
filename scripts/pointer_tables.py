#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""pointer_tables.py [--check]: every table of function pointers in the data of the US executable, config/us/pointer_tables.tsv (ROADMAP item 4).

A port that maps retail's data at its PS2 addresses must rewrite each of these tables to its own function pointers, so it needs the list. One row per
run of at least two entries, each a word that is the address of a function start (the split's units, `build/splat`), found after the last
function. `stride` is the bytes between entries: 4 for a plain array (callback and binding tables), 8 for g++ 2.95 vtable slots, which store
a pair {delta, function} (the word between two functions is not a function start: `delta`, usually 0). `targets` are the hex addresses of
the entries in order. A run is a measurement of the bytes, not a typed table: a word that happens to equal a function start inside a data array
shows up as a short run, and a table whose entry is not a function start (a jump into the middle of a function, a null slot) is split in two.
Needs `make elf` first (`build/splat`) and `work/elf/SCUS_973.16`. With --check it exits 1 when the committed table is stale, and passes with a notice when the executable or the split is missing (CI).
"""
import os
import struct
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
TABLE = os.path.join(ROOT, 'config', 'us', 'pointer_tables.tsv')
IMAGE = os.path.join(ROOT, 'work', 'elf', 'SCUS_973.16')
HEADER = 'address\tstride\tcount\ttargets\n'


def function_starts():
    sys.path.insert(0, os.path.join(ROOT, 'scripts', 'build'))
    from asm_units import read_units
    os.chdir(ROOT)
    _, units = read_units('build/splat')
    return {unit['address'] for unit in units}


def load_words():
    """(base address, words) of the file-backed part of the image's first segment (code and data; the bss has no bytes)."""
    sys.path.insert(0, ROOT)
    from elftools.elf.elffile import ELFFile
    with open(IMAGE, 'rb') as handle:
        segment = next(ELFFile(handle).iter_segments())
        base, raw = segment['p_vaddr'], segment.data()
    count = len(raw) // 4
    return base, struct.unpack('<%dI' % count, raw[:count * 4])


def find_runs(base, words, starts, stride, first_address):
    """Runs of entries `stride` bytes apart that are all function starts. For stride 8 the word between two entries must not be one."""
    step = stride // 4
    runs, index = [], (first_address - base) // 4
    while index < len(words):
        if words[index] not in starts:
            index += 1
            continue
        targets, cursor = [], index
        while cursor < len(words) and words[cursor] in starts:
            if step == 2 and cursor > index and words[cursor - 1] in starts:
                break
            targets.append(words[cursor])
            cursor += step
        if len(targets) >= 2:
            runs.append((base + index * 4, stride, targets))
            index = cursor
        else:
            index += 1
    return runs


def build():
    starts = function_starts()
    base, words = load_words()
    first_address = max(starts) + 4
    dense = find_runs(base, words, starts, 4, first_address)
    covered = {address + offset * 4 for address, _, targets in dense for offset in range(len(targets))}
    pairs = []
    for address, stride, targets in find_runs(base, words, starts, 8, first_address):
        if address not in covered:
            pairs.append((address, stride, targets))
    return sorted(dense + pairs)


def render(rows):
    lines = [HEADER]
    for address, stride, targets in rows:
        lines.append('0X%06X\t%d\t%d\t%s\n' % (address, stride, len(targets), ' '.join('%X' % target for target in targets)))
    return ''.join(lines)


def main():
    if '--check' in sys.argv and not (os.path.exists(IMAGE) and os.path.isdir(os.path.join(ROOT, 'build', 'splat'))):
        print('pointer_tables --check skipped: needs work/elf/SCUS_973.16 and build/splat (make elf)')
        return 0
    text = render(build())
    if '--check' in sys.argv:
        current = open(TABLE, encoding='utf-8').read() if os.path.exists(TABLE) else ''
        if current != text:
            print('config/us/pointer_tables.tsv is stale: run `make pointer-tables`', file=sys.stderr)
            return 1
        return 0
    with open(TABLE, 'w', encoding='utf-8') as handle:
        handle.write(text)
    print('%d tables, %d entries' % (text.count('\n') - 1, sum(int(line.split('\t')[2]) for line in text.splitlines()[1:])))
    return 0


if __name__ == '__main__':
    sys.exit(main())
