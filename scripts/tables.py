# SPDX-License-Identifier: GPL-3.0-or-later
"""Readers for the repository's tables, so each format is parsed in one place.

- read_tsv(path): the rows of a tab-separated table with a header line, as dicts; [] when the file is absent (the local ones).
- manifest(kind): src/MANIFEST.tsv ('src', matched functions) or nonmatching/MANIFEST.tsv ('nonmatching', drafts and scores).
- symbol_entries(path): the `name = 0xADDRESS; // comment` lines of a Splat symbol file (config/us/symbol_addrs.txt,
  config/matching/symbol_addrs.txt, build/splat/undefined_syms_auto.txt), as (name, address, comment) in file order.
- symbol_attribute(comment, key): a `key:value` attribute of such a comment (`type:func size:0x11C`), None when absent.

Scripts that run under `python3 -I` reach this module through `sys.path` (scripts/ is not a package)."""

import csv
import functools
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

SYMBOL_LINE = re.compile(r'\s*([^\s=/]+)\s*=\s*0x([0-9A-Fa-f]+)\s*;(.*)')


def read_tsv(path):
    """[{column: value}] of a tab-separated table with a header line; [] when the file does not exist."""
    if not os.path.exists(path):
        return []
    with open(path, encoding='utf-8', newline='') as handle:
        return list(csv.DictReader(handle, delimiter='\t'))


def manifest(kind='src'):
    """The rows of src/MANIFEST.tsv (kind 'src') or nonmatching/MANIFEST.tsv (kind 'nonmatching')."""
    if kind not in ('src', 'nonmatching'):
        raise ValueError(f'unknown manifest {kind!r}')
    return read_tsv(os.path.join(ROOT, kind, 'MANIFEST.tsv'))


def renamed_globals():
    """{name: address} of the globals config/names/own_renames.tsv gave a name that carries no address."""
    rows = read_tsv(os.path.join(ROOT, 'config', 'names', 'own_renames.tsv'))
    return {row['new']: int(row['address'], 16) for row in rows if not row['old'].startswith('func_')}


ADDRESS_NAME = re.compile(r'^[A-Z]{1,3}_([0-9A-Fa-f]{8})$')  # a retail address name (B_002DD548)


@functools.lru_cache(maxsize=None)
def _renamed_addresses():
    return renamed_globals()


def global_address(name):
    """The retail address of a global, from its name (an address name, or one config/names/own_renames.tsv gave); else None."""
    match = ADDRESS_NAME.match(name)
    return int(match.group(1), 16) if match else _renamed_addresses().get(name)


def symbol_entries(path):
    """(name, address, comment) of every symbol line of a Splat symbol file, in file order; comment is the text after the `;`.
    The file must exist: a missing symbol file is a setup error, not an empty table."""
    with open(path, encoding='utf-8') as handle:
        for line in handle:
            match = SYMBOL_LINE.match(line)
            if match:
                yield match.group(1), int(match.group(2), 16), match.group(3)


def symbol_attribute(comment, key):
    """The value of `key:value` in a symbol line's comment (`// type:func size:0x11C`), None when the key is absent."""
    match = re.search(r'(?:^|[\s/])' + re.escape(key) + r':(\S+)', comment)
    return match.group(1) if match else None
