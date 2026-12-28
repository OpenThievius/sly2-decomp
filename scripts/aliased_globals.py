#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""aliased_globals.py [--write] - config/us/aliased_globals.tsv, the globals that one source names as an object and another names by an address inside it.

  python3 scripts/aliased_globals.py            print the summary
  python3 scripts/aliased_globals.py --write    write config/us/aliased_globals.tsv

Retail's code names every address it touches, so a splat symbol (`B_004425D4`, `g_2ddf0c`) can sit in the middle of an object another source declares whole
(`B_004425D0`, a struct of thread ids; `g_2dded0`, the clock). At retail they are one object. On a host each name is its own object, so a word written through
one name is not the word another name reads: StartupFrame started the render thread with the id of a variable nobody had written (the port's whole-game run,
2026-12-01), and every source that read the real time as `g_2ddf0c` read a constant while the clock updated `g_2dded0`.

The table lists each such pair found in src/: the container (its name, size and source), the alias and its offset, and the sources that name the alias. A size comes
from the declared type (a scalar, a pointer, an array with a dimension, a struct whose header has a SLY2_SIZE_CHECK or a simple local struct) or, for an array with no
dimension, from the largest constant index used in the same file. A container whose size is not known is not listed, so the table is a lower bound. The fix for a row is to
read the alias as a member of the container (`B_004425D0.render`, `g_2dded0.tReal`) in the shared header; each source then needs its own check against retail.
`B_003DD490` (the world, SW) contains most of the rows: its fields were named as globals one by one."""
import argparse
import collections
import csv
import glob
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tables  # noqa: E402

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
OUTPUT = os.path.join(ROOT, 'config', 'us', 'aliased_globals.tsv')
FIELDS = ['container', 'container_bytes', 'container_source', 'alias', 'offset', 'alias_sources', 'host_macro_sources']
SCALAR_SIZES = {'int': 4, 's32': 4, 'u32': 4, 'unsigned': 4, 'float': 4, 'f32': 4, 'long': 8, 's64': 8, 'u64': 8, 'short': 2, 's16': 2, 'u16': 2,
                'char': 1, 's8': 1, 'u8': 1, 'QW': 16}
GLOBAL_NAME = r'(?:(?:B|D|RO)_(?:[A-Z]+_)?[0-9A-Fa-f]{8}|g_[0-9a-f]{6}|' + '|'.join(sorted(tables.renamed_globals(), key=len, reverse=True)) + r')'
DECLARATION = re.compile(rf'^\s*(?:extern\s+(?:"C"\s+)?)?(?:const\s+)?(?:struct\s+)?([A-Za-z_]\w*)\s*(\*)?\s*({GLOBAL_NAME})\s*(\[[^\]]*\])?\s*;', re.M)


def read(path):
    with open(path, encoding='utf-8', errors='replace') as handle:
        return handle.read()


def address_of(name):
    if name in tables.renamed_globals():
        return tables.renamed_globals()[name]
    match = re.search(r'([0-9A-Fa-f]{8})$', name)
    return int(match.group(1), 16) if match else int(name[2:], 16)


def header_sizes():
    sizes = dict(SCALAR_SIZES)
    for path in glob.glob(os.path.join(ROOT, 'include', '*.h')):
        for match in re.finditer(r'SLY2_SIZE_CHECK\(\s*(\w+)\s*,\s*(0x[0-9A-Fa-f]+|\d+)\s*\)', read(path)):
            sizes[match.group(1)] = int(match.group(2), 0)
    return sizes


def local_struct_sizes(text, sizes):
    """The sizes of the simple structs a source defines itself (only scalar, pointer and array members), added to `sizes`."""
    for match in re.finditer(r'struct\s+(\w+)\s*\{([^{}]*)\}\s*;', text):
        total, known = 0, True
        for member in match.group(2).split(';'):
            member = member.strip()
            if not member:
                continue
            parsed = re.match(r'(?:const\s+)?(\w+)\s*(\*)?\s*\w+\s*(\[(\d+)\])?$', member)
            if not parsed:
                known = False
                break
            member_size = 4 if parsed.group(2) else sizes.get(parsed.group(1))
            if member_size is None:
                known = False
                break
            total += member_size * (int(parsed.group(4)) if parsed.group(4) else 1)
        if known:
            sizes.setdefault(match.group(1), total)


def declared_size(type_name, is_pointer, dimension, name, text, sizes):
    element = 4 if is_pointer else sizes.get(type_name)
    if element is None:
        return None
    if dimension is None:
        return element
    counted = re.match(r'\[(\d+|0x[0-9A-Fa-f]+)\]', dimension)
    if counted:
        return element * int(counted.group(1), 0)
    indexes = [int(found, 0) for found in re.findall(rf'\b{name}\s*\[\s*(\d+|0x[0-9A-Fa-f]+)\s*\]', text)]
    return element * (max(indexes) + 1) if indexes else None


def build():
    sizes = header_sizes()
    declarations = []
    for path in sorted(glob.glob(os.path.join(ROOT, 'src', '**', '*.c*'), recursive=True)):
        if not path.endswith(('.c', '.cpp')):
            continue
        text = read(path)
        file_sizes = dict(sizes)  # a struct a source defines itself is known in that source only
        local_struct_sizes(text, file_sizes)
        relative = os.path.relpath(path, os.path.join(ROOT, 'src'))
        for match in DECLARATION.finditer(text):
            type_name, is_pointer, name, dimension = match.groups()
            # a host branch (`#ifdef __mips__ extern ...; #else #define NAME member #endif`) reads the container's member on a host: resolved there,
            # still retail's wording on MIPS (the typed member changed the compiler's schedule): listed apart
            macro = bool(re.search(rf'^\s*#\s*define\s+{name}\b', text, re.M))
            declarations.append((address_of(name), name, declared_size(type_name, is_pointer, dimension, name, text, file_sizes), relative, macro))
    by_address = collections.defaultdict(list)
    for declaration in declarations:
        by_address[declaration[0]].append(declaration)
    rows, seen = [], set()
    for address in sorted(by_address):
        for container in by_address[address]:
            size = container[2]
            if not size or size <= 4:
                continue
            for other in sorted(by_address):
                if address < other < address + size and (address, other) not in seen:
                    seen.add((address, other))
                    unresolved = sorted({declaration[3] for declaration in by_address[other] if not declaration[4]})
                    resolved = sorted({declaration[3] for declaration in by_address[other] if declaration[4]})
                    if unresolved or resolved:
                        rows.append({'container': container[1], 'container_bytes': size, 'container_source': container[3], 'alias': by_address[other][0][1],
                                     'offset': f'0x{other - address:X}', 'alias_sources': ';'.join(unresolved), 'host_macro_sources': ';'.join(resolved)})
    return rows


def render(rows):
    return '\n'.join(['\t'.join(FIELDS)] + ['\t'.join(str(row[field]) for field in FIELDS) for row in rows]) + '\n'


def main():
    parser = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    parser.add_argument('--write', action='store_true')
    arguments = parser.parse_args()
    rows = build()
    containers = collections.Counter(row['container'] for row in rows)
    open_rows = [row for row in rows if row['alias_sources']]
    print(f'{len(rows)} aliased globals in {len(containers)} containers: ' + ', '.join(f'{name} {count}' for name, count in containers.most_common(6)))
    print(f'{len(open_rows)} still read as a separate global in some source ({sum(len(row["alias_sources"].split(";")) for row in open_rows)} uses); '
          f'{sum(len(row["host_macro_sources"].split(";")) for row in rows if row["host_macro_sources"])} source uses resolved by a host macro')
    if arguments.write:
        with open(OUTPUT, 'w', encoding='utf-8', newline='') as handle:
            handle.write(render(rows))
        print(f'wrote {os.path.relpath(OUTPUT, ROOT)}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
