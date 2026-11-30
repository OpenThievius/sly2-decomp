#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""host_aliases.py [--check]: config/us/host_aliases.tsv, the matched functions that retail names the gcc 2.95 way, split for a host port.

  python3 scripts/host_aliases.py            (writes the file)
  python3 scripts/host_aliases.py --check    (exits 1 when the file is not current)

A host compiler names a free function `_Z6CopyAbPvS_j` and a method `_ZN18CBinaryInputStream7U16ReadEv`, and retail's own name for the
same function is `CopyAb__FPvT0Ui` and `U16Read__18CBinaryInputStream`. This lists, for every function of src/MANIFEST.tsv named the
gcc 2.95 way, what a host port needs to tell which definition a call by its host name reaches:

  address     the retail address (hex)
  symbol      our name for the function: the symbol its definition has (extern "C") or the name the source files use for it
  base        the function's own name (`CopyAb`, `U16Read`)
  class       the class of a method, empty for a free function
  arguments   gcc 2.95's encoding of the argument types after the class (`PvT0Ui`), empty for none
  unique      1 when no other function of src/MANIFEST.tsv has the same class and base (an overload would make a call by base ambiguous)

Derived from names only, so it never needs the disc or a build. Same patterns as port/tools/link_report.py (GCC2_FUNCTION, GCC2_METHOD)."""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MANIFEST = ROOT / 'src' / 'MANIFEST.tsv'
OUTPUT = ROOT / 'config' / 'us' / 'host_aliases.tsv'
HEADER = 'address\tsymbol\tbase\tclass\targuments\tunique'
GCC2_FUNCTION = re.compile(r'^(?P<base>[A-Za-z_]\w*?)__F(?P<arguments>[A-Za-z0-9_]+)$')
GCC2_METHOD = re.compile(r'^(?P<base>[A-Za-z_]\w*?)__(?P<length>\d+)(?P<rest>[A-Za-z_].*)$')
ADDRESS_SUFFIX = re.compile(r'_[0-9A-F]{6}$')


def split(name):
    """(base, class, arguments) of a name the gcc 2.95 way, else None."""
    if ADDRESS_SUFFIX.search(name):
        return None
    free = GCC2_FUNCTION.match(name)
    if free:
        return free.group('base'), '', free.group('arguments')
    method = GCC2_METHOD.match(name)
    if method:
        length = int(method.group('length'))
        rest = method.group('rest')
        if length <= len(rest):
            return method.group('base'), rest[:length], rest[length:]
    return None


def rows():
    found = []
    for line in MANIFEST.read_text(encoding='utf-8').splitlines()[1:]:
        columns = line.split('\t')
        if len(columns) < 2 or not columns[0].startswith('0X'):
            continue
        parts = split(columns[1])
        if parts:
            found.append((int(columns[0], 16), columns[1], *parts))
    count = {}
    for _, _, base, owner, _ in found:
        count[(owner, base)] = count.get((owner, base), 0) + 1
    return ['%#X\t%s\t%s\t%s\t%s\t%d' % (address, symbol, base, owner, arguments, 1 if count[(owner, base)] == 1 else 0)
            for address, symbol, base, owner, arguments in sorted(found)]


def text():
    return HEADER + '\n' + '\n'.join(rows()) + '\n'


def main():
    current = text()
    if '--check' in sys.argv:
        return 0 if OUTPUT.exists() and OUTPUT.read_text(encoding='utf-8') == current else 1
    OUTPUT.write_text(current, encoding='utf-8')
    return 0


if __name__ == '__main__':
    sys.exit(main())
