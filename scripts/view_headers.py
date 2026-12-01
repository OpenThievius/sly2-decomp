#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""view_headers.py [--write] - config/us/view_headers.tsv, the flat `*VIEW` structs of include/ and the sources that use them.

  python3 scripts/view_headers.py            print the summary
  python3 scripts/view_headers.py --write    write config/us/view_headers.tsv

A `*VIEW` struct (SWVIEW, JTVIEW, MENUVIEW...) is a flat C view of a C++ class: retail's offsets with 4-byte pointers, for the sources written in C
(a C source cannot include the class) and for constructors that store a vtable by hand. On a host, where a pointer is 8 bytes, a view reads the
wrong word of the object, so every source that uses one is a host trap. The table lists, for each view, the header that defines it, the class it
views and the header of that class (empty when only a view exists), and the sources that name it: how many, how many of them are C, and their paths.
What would let a host run them is the sources as C++ over the class (each needs `extern "C"` and one `make elf`; SWVIEW was done that way), or a
host layout in the view header. The table is a snapshot: regenerate it with --write after a change to a source or header that names a view."""
import argparse
import glob
import os
import re
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
OUTPUT = os.path.join(ROOT, 'config', 'us', 'view_headers.tsv')
FIELDS = ['view', 'header', 'class', 'class_header', 'sources', 'c_sources', 'paths']
VIEW_NAME = r'[A-Z][A-Za-z0-9]*VIEW'


def read(path):
    with open(path, encoding='utf-8', errors='replace') as handle:
        return handle.read()


def view_definitions(headers):
    """{view name: header path} of the structs `struct XVIEW {` or `typedef struct XVIEW {` ... `} XVIEW;` defined in the headers."""
    found = {}
    for path in headers:
        text = read(path)
        for match in re.finditer(rf'struct\s+({VIEW_NAME})\s*\{{', text):
            found.setdefault(match.group(1), path)
    return found


def class_header(name, headers):
    """The header that defines the class a view stands for (`struct CLASS` or `class CLASS`, with a body), or ''."""
    for path in sorted(headers, key=lambda path: os.path.basename(path) != name.lower() + '.h'):  # the class's own header first
        if re.search(rf'(?:struct|class)\s+{name}\b[^;{{]*\{{', re.sub(r'/\*.*?\*/', '', read(path), flags=re.S)):
            return os.path.relpath(path, ROOT)
    return ''


def users(view, sources):
    return [path for path, text in sources if re.search(rf'\b{view}\b', text)]


def build():
    headers = sorted(glob.glob(os.path.join(ROOT, 'include', '*.h')))
    sources = [(path, read(path)) for path in sorted(glob.glob(os.path.join(ROOT, 'src', '**', '*.c*'), recursive=True))
               if path.endswith(('.c', '.cpp'))]
    rows = []
    for view, header in sorted(view_definitions(headers).items()):
        name = view[:-len('VIEW')]
        used = [os.path.relpath(path, ROOT) for path in users(view, sources)]
        rows.append({'view': view, 'header': os.path.relpath(header, ROOT), 'class': name, 'class_header': class_header(name, headers),
                     'sources': len(used), 'c_sources': sum(path.endswith('.c') for path in used), 'paths': ';'.join(used)})
    rows.sort(key=lambda row: (-row['sources'], row['view']))
    return rows


def render(rows):
    return '\n'.join(['\t'.join(FIELDS)] + ['\t'.join(str(row[field]) for field in FIELDS) for row in rows]) + '\n'


def main():
    parser = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    parser.add_argument('--write', action='store_true')
    arguments = parser.parse_args()
    rows = build()
    print(f'{len(rows)} views, {sum(row["sources"] for row in rows)} source uses, {sum(row["c_sources"] for row in rows)} in C')
    for row in rows:
        print(f'  {row["view"]:16} {row["sources"]:3} sources ({row["c_sources"]} C)  class header: {row["class_header"] or "none"}')
    if arguments.write:
        with open(OUTPUT, 'w', encoding='utf-8', newline='') as handle:
            handle.write(render(rows))
        print(f'wrote {os.path.relpath(OUTPUT, ROOT)}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
