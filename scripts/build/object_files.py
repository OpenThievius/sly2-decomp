# SPDX-License-Identifier: GPL-3.0-or-later
"""object_files.py: what link_image.py reads from an object or a linked ELF, as functions a test can import (link_image.py links the image
when it is imported).

function_offset() and inspect() read one compiled object (its function's offset in .text; its text size, undefined names and own rodata, or
None when it cannot stand in for the assembly), text_and_relocations() its .text and relocations, loaded_sections() the loaded sections of a
linked ELF32, and chunk_groups() splits the link statements into runs that keep each object's statements together."""
import functools
import os
import re
import struct
import sys

import elfmini

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))  # scripts/: tables
import tables  # noqa: E402

ADDRESS_NAME = tables.ADDRESS_NAME


def function_offset(object_path, name):
    """Offset of the function in the object's .text (the compiler can emit a local helper in front of it), or 0."""
    elf = elfmini.Elf.read(object_path)
    text_index = elf.section_index('.text')
    offsets = [value for symbol_name, value, _, _, index in elf.symbols() if index == text_index and (symbol_name == name or symbol_name.startswith(name + '__'))]
    return offsets[0] if len(offsets) == 1 else 0


def inspect(object_path, by_name=None):
    """(text size, undefined symbol names, own rodata size) of an object, or None when it cannot stand in for assembly: a
    relocation into a section other than .text means the function uses its own data (jump table, literal), which the image
    keeps elsewhere. With a `by_name` set (whole files only), a relocation against a .bss object the file defines under a
    name that gives its retail address (tables.global_address) is allowed and its name added to the set: link_whole_data() resolves it to that address."""
    elf = elfmini.Elf.read(object_path)
    text = elf.section('.text')
    if text is None:
        return None
    symbols = elf.symbols()
    undefined = set()
    uses_rodata = False
    for _, _, symbol_index in elf.relocations('.rel.text'):
        symbol_name, _, _, _, index = symbols[symbol_index]
        if index == elfmini.SHN_UNDEF:
            undefined.add(symbol_name)
        elif index < elfmini.SHN_LORESERVE:
            section_name = elf.sections[index]['name']
            if section_name == '.rodata':
                uses_rodata = True
            elif by_name is not None and section_name in ('.bss', '.sbss') and tables.global_address(symbol_name) is not None:
                by_name.add(symbol_name)
            elif section_name != '.text':
                return None
    rodata = elf.section('.rodata')
    return text['size'], undefined, (rodata['size'] if uses_rodata and rodata else 0)


@functools.lru_cache(maxsize=None)
def text_and_relocations(object_path):
    """(.text bytes, [(offset, relocation type, symbol name)]) of an object. definitions() asks for each undefined name of an object in turn,
    and parsing the object again for each one was a third of the time of a link: an object does not change during a run."""
    elf = elfmini.Elf.read(object_path)
    text = elf.section('.text')
    symbols = elf.symbols()
    return elf.data[text['offset']:text['offset'] + text['size']], [(offset, kind, symbols[index][0]) for offset, kind, index in elf.relocations('.rel.text')]


def loaded_sections(path):
    """[(name, address, offset, size)] of the sections of a linked ELF32 that carry bytes at an address (SHT_PROGBITS, SHF_ALLOC), read with struct:
    pyelftools took seconds per file here."""
    data = open(path, 'rb').read()
    section_offset = struct.unpack_from('<I', data, 0x20)[0]
    entry_size, count, names_index = struct.unpack_from('<HHH', data, 0x2E)
    headers = [struct.unpack_from('<10I', data, section_offset + index * entry_size) for index in range(count)]
    names = data[headers[names_index][4]:headers[names_index][4] + headers[names_index][5]]
    found = []
    for name, kind, flags, address, offset, size, *_ in headers:
        if kind == 1 and flags & 2 and size:
            found.append((names[name:names.index(b'\0', name)].decode(), address, offset, size))
    return found, data


def chunk_groups(statements, count):
    """Splits [(line, object path)] into `count` lists that keep every object's statements together (an object's text and its own rodata must
    link in the same run: its code refers to its rodata) and are about the same size. GNU ld matches each statement against every input
    file, so one link costs statements times files: eight runs of an eighth of each take about a fiftieth of the time of one."""
    parent = {}
    def find(item):
        while parent.setdefault(item, item) != item:
            parent[item] = parent[parent[item]]
            item = parent[item]
        return item
    for _, path in statements:
        find(path)
    groups = {}
    for index, (_, path) in enumerate(statements):
        groups.setdefault(find(path), []).append(index)
    chunks = [[] for _ in range(count)]
    for members in sorted(groups.values(), key=len, reverse=True):
        min(chunks, key=len).extend(members)
    return [sorted(chunk) for chunk in chunks if chunk]
