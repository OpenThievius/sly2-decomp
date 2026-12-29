#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""scalar_pointer_globals.py [--write] - config/us/global_views.tsv, globals one source reads as an integer or through a local struct and another through the real type.

  python3 scripts/scalar_pointer_globals.py            print the summary
  python3 scripts/scalar_pointer_globals.py --write    write config/us/global_views.tsv

Two splits that retail's 4-byte pointers hide and a 64-bit host does not (the port's whole-game run, 2026-12-02):
  scalar   a global declared `int`/`s32`/`u32` in one source and as a pointer in another. A host holds an address in it, and the source that reads it as an int
           passes half of it (the DMA channels `g_2de594`/`g_2de598`: `FrameRenderLoop` passed them to the DMA send as `int`).
  local    a global declared with a struct a source defines itself in one source and with a type of include/ in another. The local struct has retail's fixed
           offsets with 4-byte pointers, so on a host it reads another word than the class (`MPEGSTATE.sema` at 0x23C, `CMpeg::sema` at 0x268).
A row is a lead, not a verdict: an int declaration whose address is only taken (`&B_004520A8`) is harmless. The table is a snapshot; regenerate it with --write."""
import argparse
import collections
import glob
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tables  # noqa: E402

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
OUTPUT = os.path.join(ROOT, 'config', 'us', 'global_views.tsv')
FIELDS = ['global', 'kind', 'scalar_or_local_sources', 'real_type', 'real_type_sources']
NAME = r'(?:(?:B|D|RO)_[0-9A-F]{8}|g_[0-9a-f]{6}|' + '|'.join(sorted(tables.renamed_globals(), key=len, reverse=True)) + r')'
DECLARATION = re.compile(rf'^[ \t]*extern\s+(?:"C"\s+)?(?:const\s+)?(?:struct\s+)?(\w+)\s*(\*+)?\s*({NAME})\s*(\[[^\]]*\])?\s*;', re.M)
INTEGERS = {'int', 's32', 'u32', 'unsigned', 'long'}
PLAIN = INTEGERS | {'char', 'float', 'f32', 'u8', 's8', 's16', 'u16', 'short', 'QW', 's64', 'u64'}


def read(path):
    with open(path, encoding='utf-8', errors='replace') as handle:
        return handle.read()


def header_types():
    found = set()
    for path in glob.glob(os.path.join(ROOT, 'include', '*.h')):
        found.update(re.findall(r'(?:struct|class|union)\s+(\w+)\s*(?:[:{]|\s*$)', read(path), re.M))
        found.update(re.findall(r'\}\s*(\w+)\s*;', read(path)))
    return found


def build():
    known = header_types()
    seen = collections.defaultdict(lambda: collections.defaultdict(set))
    for path in sorted(glob.glob(os.path.join(ROOT, 'src', '**', '*.c*'), recursive=True)):
        if not path.endswith(('.c', '.cpp')):
            continue
        text = read(path)
        relative = os.path.relpath(path, os.path.join(ROOT, 'src'))
        local = set(re.findall(r'struct\s+(\w+)\s*\{', text)) - known
        for type_name, stars, name, array in DECLARATION.findall(text):
            if stars:
                seen[name]['pointer ' + type_name].add(relative)
            elif type_name in INTEGERS and not array:
                seen[name]['scalar'].add(relative)
            elif type_name in local:
                seen[name]['local ' + type_name].add(relative)
            elif type_name not in PLAIN and type_name in known:
                seen[name]['real ' + type_name].add(relative)
    rows = []
    for name in sorted(seen):
        kinds = seen[name]
        pointers = sorted(key for key in kinds if key.startswith('pointer ') or key.startswith('real '))
        if not pointers:
            continue
        for key in sorted(kinds):
            if key == 'scalar' or key.startswith('local '):
                rows.append({'global': name, 'kind': key.split()[0], 'scalar_or_local_sources': ';'.join(sorted(kinds[key])),
                             'real_type': pointers[0].split(' ', 1)[1] + (' *' if pointers[0].startswith('pointer') else ''),
                             'real_type_sources': ';'.join(sorted(kinds[pointers[0]]))[:200]})
    return rows


def render(rows):
    return '\n'.join(['\t'.join(FIELDS)] + ['\t'.join(str(row[field]) for field in FIELDS) for row in rows]) + '\n'


def main():
    parser = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    parser.add_argument('--write', action='store_true')
    arguments = parser.parse_args()
    rows = build()
    counts = collections.Counter(row['kind'] for row in rows)
    print(f'{len(rows)} leads: ' + ', '.join(f'{count} {kind}' for kind, count in sorted(counts.items())))
    if arguments.write:
        with open(OUTPUT, 'w', encoding='utf-8', newline='') as handle:
            handle.write(render(rows))
        print(f'wrote {os.path.relpath(OUTPUT, ROOT)}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
