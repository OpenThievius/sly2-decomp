#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""suffixed_globals.py [--write] - config/us/suffixed_globals.tsv, the globals a source names with a function address after the retail name.

  python3 scripts/suffixed_globals.py            print the summary
  python3 scripts/suffixed_globals.py --write    write config/us/suffixed_globals.tsv

The whole-file generator gives a global that a file declares under its own spelling a suffixed name (`B_003DD490_154E10`: the world, as the file at 0x154E10 names
it) so two files that declare one address with different types do not clash. At retail the linker puts them all at the one address. On a host each name is
its own object, and a suffixed name has no definition at all, so it does not link, or, when the port defines it, it is not the object the other sources use.
The table lists each suffixed name, the name it stands for and that name's address, the file's address, the sources that name it and whether some source
declares the base name itself (the object a host defines). A port defines each row as an alias of its base (`attribute((alias))` or a linker defsym);
a source reads the base name instead once the type is shared. A snapshot: regenerate it with --write."""
import argparse
import collections
import glob
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tables  # noqa: E402

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
OUTPUT = os.path.join(ROOT, 'config', 'us', 'suffixed_globals.tsv')
FIELDS = ['alias', 'base', 'address', 'file_address', 'sources', 'base_declared_in']
BASE = r'(?:B|D|RO)_[0-9A-F]{8}|g_[0-9a-f]{6}|' + '|'.join(sorted(tables.renamed_globals(), key=len, reverse=True))
SUFFIXED = re.compile(r'\b(' + BASE + r')_([0-9A-F]{5,6})\b')


def build():
    uses = collections.defaultdict(set)
    plain = collections.defaultdict(set)
    paths = sorted(glob.glob(os.path.join(ROOT, 'src', '**', '*.c*'), recursive=True)) + sorted(glob.glob(os.path.join(ROOT, 'include', '*.h')))
    for path in paths:
        if not path.endswith(('.c', '.cpp', '.h')):
            continue
        with open(path, encoding='utf-8', errors='replace') as handle:
            text = handle.read()
        relative = os.path.relpath(path, ROOT)
        for match in SUFFIXED.finditer(text):
            uses[match.group(0)].add(relative)
        for match in re.finditer(r'\b(' + BASE + r')\b(?!_[0-9A-F])', text):
            plain[match.group(1)].add(relative)
    rows = []
    for alias in sorted(uses):
        match = SUFFIXED.fullmatch(alias)
        base, suffix = match.group(1), match.group(2)
        named = tables.renamed_globals().get(base)
        address = f'{named:X}' if named else base[-8:] if base[0] != 'g' else base[2:]
        rows.append({'alias': alias, 'base': base, 'address': '0x' + address.upper().lstrip('0'), 'file_address': '0x' + suffix,
                     'sources': ';'.join(sorted(uses[alias])), 'base_declared_in': ';'.join(sorted(plain.get(base, ())))[:300]})
    return rows


def render(rows):
    return '\n'.join(['\t'.join(FIELDS)] + ['\t'.join(str(row[field]) for field in FIELDS) for row in rows]) + '\n'


def main():
    parser = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    parser.add_argument('--write', action='store_true')
    arguments = parser.parse_args()
    rows = build()
    bases = {row['base'] for row in rows}
    print(f'{len(rows)} suffixed globals of {len(bases)} objects; {sum(1 for row in rows if not row["base_declared_in"])} with no source declaring the base name')
    if arguments.write:
        with open(OUTPUT, 'w', encoding='utf-8', newline='') as handle:
            handle.write(render(rows))
        print(f'wrote {os.path.relpath(OUTPUT, ROOT)}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
