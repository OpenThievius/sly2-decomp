#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""link_image.py: the image with the compiled C swapped in for the assembly of the functions it reproduces.

Needs build/splat (make elf's split) and the objects of src/ compiled by ninja (build/units/<file>.o). For every matched
function whose object is usable, the function's assembly is dropped from build/splat/asm/text.s and the object is
linked at the function's address instead; the rest of the assembly is assembled in runs. After linking, every swapped
function's bytes are compared with the retail ones and the ones that differ (relocations into the object's own data,
unresolved names, size) fall back to assembly. A whole file (config/us/whole_files.tsv) is linked as one object over its range and
compared as a whole; if it differs, its functions come from assembly (a function inside a whole file has no source of its own). Writes build/image/image.bin and config/us/swapped.tsv (address, name)."""
import concurrent.futures
import functools
import hashlib
import json
import os
import re
import shutil
import struct
import subprocess
import time
import sys

from elftools.elf.elffile import ELFFile

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))  # scripts/: tables
import tables  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
os.chdir(ROOT)
BINUTILS = os.path.join('tools', 'binutils-mips-ps2-decompals', 'mips-ps2-decompals')
SPLAT = os.path.join('build', 'splat')
BUILD = os.path.join('build', 'image')
RUNS = os.path.join(BUILD, 'runs')
UNITS = os.path.join('build', 'units')
# trim_object writes a copy only for the objects that need one in this link, and make_objdiff.py prefers a copy when it exists: clear the
# copies of an earlier link first, or an object that no longer needs trimming is read stale from there
shutil.rmtree(os.path.join(BUILD, 'trimmed'), ignore_errors=True)
shutil.rmtree(os.path.join(BUILD, 'byname'), ignore_errors=True)
RETAIL = os.path.join('work', 'elf', 'SCUS_973.16')
TEXT_START, TEXT_END, FILE_OFFSET_OF_TEXT = 0x100000, 0x259DF0, 0x80
RODATA_START, RODATA_END = 0x262380, 0x2AC864
ADDRESS_NAME = re.compile(r'^([A-Z]{1,3})_([0-9A-Fa-f]{8})$')
import zero_objects  # noqa: E402  (scripts/build)

os.makedirs(RUNS, exist_ok=True)
os.makedirs(os.path.join(BUILD, 'data'), exist_ok=True)
retail = open(RETAIL, 'rb').read()
# the rodata and data pieces Splat cut out (gen_splat_config.py --pieces), as one byte string from RODATA_START on
piece_list = [(name, int(start, 16), int(size)) for name, start, size in (line.rstrip('\n').split('\t') for line in open(os.path.join('config', 'us', 'pieces.tsv')))]
piece_starts = {start for _, start, _ in piece_list}
region_end = piece_list[-1][1] + piece_list[-1][2]
region_offset = FILE_OFFSET_OF_TEXT + RODATA_START - TEXT_START
region = retail[region_offset:region_offset + region_end - RODATA_START]
# a piece is linked from its per-symbol assembly (build/splat/asm/data/<name>.<kind>.s) unless that did not reproduce the retail
# bytes (or a swapped function's own rodata sits inside it): then the raw bytes stand in for it
piece_ranges = {(start, start + size): name for name, start, size in piece_list}

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from asm_units import read_units, whole_files  # noqa: E402
import elfmini  # noqa: E402
header, functions = read_units(SPLAT)
by_address = {function['address']: function for function in functions}

symbols = {}  # name -> address, from Splat's input
for name, address, _ in tables.symbol_entries(os.path.join('config', 'us', 'symbol_addrs.txt')):
    symbols[name] = address
for name, address, _ in tables.symbol_entries(os.path.join(SPLAT, 'undefined_syms_auto.txt')):
    symbols.setdefault(name, address)

def function_offset(object_path, name):
    """Offset of the function in the object's .text (the compiler can emit a local helper in front of it), or 0."""
    elf = elfmini.Elf.read(object_path)
    text_index = elf.section_index('.text')
    offsets = [value for symbol_name, value, _, _, index in elf.symbols() if index == text_index and (symbol_name == name or symbol_name.startswith(name + '__'))]
    return offsets[0] if len(offsets) == 1 else 0

def trim_object(object_path, start, size, keep):
    """A copy of the object whose .text (and the relocations in it) is the `size` bytes from `start`, padded to `keep`: the compiler emits the local
    helpers a function needs (a destructor, say) before or behind it, which the retail image keeps elsewhere. The section is
    rewritten in place and only its header changes size."""
    blob = bytearray(open(object_path, 'rb').read())
    section_table, entry_size, count, names_index = (int.from_bytes(blob[at:at + width], 'little') for at, width in ((0x20, 4), (0x2E, 2), (0x30, 2), (0x32, 2)))
    header = lambda index, field, width=4: int.from_bytes(blob[section_table + index * entry_size + field:section_table + index * entry_size + field + width], 'little')
    name_at = lambda index: header(names_index, 16) + header(index, 0)
    name = lambda index: bytes(blob[name_at(index):blob.index(0, name_at(index))]).decode()
    text_index = next(index for index in range(count) if name(index) == '.text')
    relocation_index = next(index for index in range(count) if header(index, 4) == 9 and header(index, 28) == text_index)
    entries = [bytes(blob[header(relocation_index, 16) + at:header(relocation_index, 16) + at + 8]) for at in range(0, header(relocation_index, 20), 8)]
    kept = [(int.from_bytes(entry[:4], 'little') - start).to_bytes(4, 'little') + entry[4:] for entry in entries
            if start <= int.from_bytes(entry[:4], 'little') < start + keep]
    symbol_table = next(index for index in range(count) if header(index, 4) == 2)  # SHT_SYMTAB: move the symbols into the cut text
    symbols_at = header(symbol_table, 16)
    for entry in range(0, header(symbol_table, 20), 16):
        value, shndx = (int.from_bytes(blob[symbols_at + entry + at:symbols_at + entry + at + width], 'little') for at, width in ((4, 4), (14, 2)))
        if shndx != text_index:
            continue
        if start <= value < start + keep:
            blob[symbols_at + entry + 4:symbols_at + entry + 8] = (value - start).to_bytes(4, 'little')
        else:  # the helper that was cut away: an inert local symbol
            blob[symbols_at + entry + 4:symbols_at + entry + 12] = bytes(8)
            blob[symbols_at + entry + 12] = 0
    text_at = header(text_index, 16)
    blob[text_at:text_at + keep] = blob[text_at + start:text_at + start + size] + bytes(keep - size)  # the padding is nops
    blob[header(relocation_index, 16):header(relocation_index, 16) + 8 * len(kept)] = b''.join(kept)
    blob[section_table + relocation_index * entry_size + 20:section_table + relocation_index * entry_size + 24] = (8 * len(kept)).to_bytes(4, 'little')
    blob[section_table + text_index * entry_size + 20:section_table + text_index * entry_size + 24] = keep.to_bytes(4, 'little')
    trimmed = os.path.join(BUILD, 'trimmed', os.path.relpath(object_path, UNITS).replace(os.sep, '_'))
    os.makedirs(os.path.dirname(trimmed), exist_ok=True)
    open(trimmed, 'wb').write(blob)
    return trimmed

def trim_rodata(object_path):
    """A copy of the object whose .rodata ends where its content ends: the compiler pads the section to its alignment (a 14-entry jump table
    becomes 64 bytes in a 16-aligned section), and the padding would overwrite the retail bytes that follow the table. The content ends at the
    last non-zero byte or the last relocated word (a jump table's entries are relocations, zero in the object); at most the alignment minus one
    byte is cut. Returns (path, new size); the path is unchanged when nothing is cut."""
    with open(object_path, 'rb') as handle:
        elf = ELFFile(handle)
        rodata = elf.get_section_by_name('.rodata')
        if rodata is None or not rodata['sh_size']:
            return object_path, 0
        data = rodata.data()
        end = len(data.rstrip(b'\0'))
        relocations = elf.get_section_by_name('.rel.rodata')
        for relocation in (relocations.iter_relocations() if relocations else []):
            end = max(end, relocation['r_offset'] + 4)
        end = (end + 3) & ~3
        size = max(end, len(data) - (rodata['sh_addralign'] - 1)) if rodata['sh_addralign'] > 1 else len(data)
        index = elf.get_section_index('.rodata')
    if size >= len(data):
        return object_path, len(data)
    blob = bytearray(open(object_path, 'rb').read())
    section_table, entry_size = (int.from_bytes(blob[at:at + width], 'little') for at, width in ((0x20, 4), (0x2E, 2)))
    blob[section_table + index * entry_size + 20:section_table + index * entry_size + 24] = size.to_bytes(4, 'little')
    trimmed = os.path.join(BUILD, 'trimmed', 'ro_' + os.path.relpath(object_path, UNITS).replace(os.sep, '_').replace(BUILD + os.sep, ''))
    os.makedirs(os.path.dirname(trimmed), exist_ok=True)
    open(trimmed, 'wb').write(blob)
    return trimmed, size

def trim_data(object_path, size, section_name='.data'):
    """A copy of the object whose .data (or .rodata) is `size` bytes: the compiler pads the section to its alignment (8), and the padding would
    overwrite the retail bytes that follow the piece. Returns the path (unchanged when nothing is cut)."""
    with open(object_path, 'rb') as handle:
        elf = ELFFile(handle)
        index = elf.get_section_index(section_name)
        current = elf.get_section_by_name(section_name)['sh_size']
    if current <= size:
        return object_path
    blob = bytearray(open(object_path, 'rb').read())
    section_table, entry_size = (int.from_bytes(blob[at:at + width], 'little') for at, width in ((0x20, 4), (0x2E, 2)))
    blob[section_table + index * entry_size + 20:section_table + index * entry_size + 24] = size.to_bytes(4, 'little')
    trimmed = os.path.join(BUILD, 'trimmed', 'data_' + os.path.relpath(object_path, UNITS).replace(os.sep, '_'))
    os.makedirs(os.path.dirname(trimmed), exist_ok=True)
    open(trimmed, 'wb').write(blob)
    return trimmed

def inspect(object_path, by_name=None):
    """(text size, undefined symbol names, own rodata size) of an object, or None when it cannot stand in for assembly: a
    relocation into a section other than .text means the function uses its own data (jump table, literal), which the image
    keeps elsewhere. With a `by_name` set (whole files only), a relocation against a .bss object the file defines under a
    retail address name (B_002DD548) is allowed and its name added to the set: link_whole_data() resolves it to that address."""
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
            elif by_name is not None and section_name in ('.bss', '.sbss') and ADDRESS_NAME.match(symbol_name):
                by_name.add(symbol_name)
            elif section_name != '.text':
                return None
    rodata = elf.section('.rodata')
    return text['size'], undefined, (rodata['size'] if uses_rodata and rodata else 0)

def link_whole_data(start, object_path, names):
    """A whole file that defines game objects (a C++ file's globals, built by its static initializer) keeps them in .bss, which
    retail spreads over its own .bss and .rodata. Each object the code refers to is named after its retail address, so a copy of the
    object with those names global is linked with the names assigned their addresses (definitions()); the file's .bss itself is
    placed where nothing is loaded. Returns the copy's path."""
    copy = os.path.join(BUILD, 'byname', f'whole_{start:06X}_{os.path.basename(object_path)}')
    os.makedirs(os.path.dirname(copy), exist_ok=True)
    subprocess.check_call([BINUTILS + '-objcopy', *[f'--globalize-symbol={name}' for name in sorted(names)], object_path, copy])
    return copy

def derive_rodata_base(address, object_path):
    """Where the object's own .rodata (jump tables, literals) sits in the retail image: the hi/lo pairs against the
    section symbol give base + offset in the retail instructions; None unless every pair agrees."""
    with open(object_path, 'rb') as handle:
        elf = ELFFile(handle)
        data = elf.get_section_by_name('.text').data()
        symbol_table = elf.get_section_by_name('.symtab')
        entries = [(r['r_offset'], r['r_info_type'], symbol_table.get_symbol(r['r_info_sym'])) for r in elf.get_section_by_name('.rel.text').iter_relocations()]
        rodata_index = elf.get_section_index('.rodata')
    base = FILE_OFFSET_OF_TEXT + address - TEXT_START
    signed = lambda value: value - 0x10000 if value & 0x8000 else value
    word = lambda offset, blob, origin: int.from_bytes(blob[origin + offset:origin + offset + 4], 'little')
    bases = set()
    for index, (offset, kind, symbol) in enumerate(entries):
        if kind != 5 or symbol['st_shndx'] != rodata_index:
            continue
        low = next(((o, k) for o, k, s in entries[index + 1:] if k == 6 and s['st_shndx'] == rodata_index), None)
        if low is None:
            return None
        retail_value = ((word(offset, retail, base) & 0xFFFF) << 16) + signed(word(low[0], retail, base) & 0xFFFF)
        object_value = ((word(offset, data, 0) & 0xFFFF) << 16) + signed(word(low[0], data, 0) & 0xFFFF)
        bases.add(retail_value - object_value)
    return next(iter(bases)) if len(bases) == 1 else None

retarget_failures = {}  # address -> why retarget_rodata gave up (read for skipped.tsv)
retarget_proved = {}  # address -> [(retail address, length)] of every item retarget_rodata proved equal to retail's bytes (credited as matched data)

def retarget_failed(address, reason):
    retarget_failures[address] = reason
    return None

def retarget_rodata(address, object_path):
    """For an object whose rodata the retail keeps in another layout (strings in another order, a constant in the slot before a jump table:
    no single base fits): a copy of the object whose hi/lo immediates are the retail ones, with its own .rodata linked where nothing is
    loaded (address 0, NOLOAD). The image keeps retail's rodata bytes there, so what the code reads is checked here and nowhere else:
    a string literal must equal the string retail has at the address, and any other item (a float, a jump table whose entries are
    relocations against .text, resolved to this function's address plus the addend) must equal retail's bytes from that address for as far
    as the object's item runs, up to the next item retail's code addresses. None if one does not hold."""
    with open(object_path, 'rb') as handle:
        elf = ELFFile(handle)
        text = elf.get_section_by_name('.text')
        rodata = elf.get_section_by_name('.rodata')
        symbol_table = elf.get_section_by_name('.symtab')
        relocated_rodata = elf.get_section_by_name('.rel.rodata')
        entries = [(r['r_offset'], r['r_info_type'], symbol_table.get_symbol(r['r_info_sym'])) for r in elf.get_section_by_name('.rel.text').iter_relocations()]
        data, rodata_data, text_offset = text.data(), rodata.data(), text['sh_offset']
        rodata_index = elf.get_section_index('.rodata')
        text_index = elf.get_section_index('.text')
        table_entries = [(r['r_offset'], r['r_info_type'], symbol_table.get_symbol(r['r_info_sym'])['st_shndx']) for r in relocated_rodata.iter_relocations()] if relocated_rodata is not None else []
    base = FILE_OFFSET_OF_TEXT + address - TEXT_START
    signed = lambda value: value - 0x10000 if value & 0x8000 else value
    word = lambda offset, blob, origin: int.from_bytes(blob[origin + offset:origin + offset + 4], 'little')
    resolved_rodata = bytearray(rodata_data)  # a jump table's entries are relocations: the object holds the addend, the image holds function address + addend
    for entry_offset, entry_kind, entry_section in table_entries:
        if entry_kind != 2 or entry_section != text_index or entry_offset + 4 > len(rodata_data):
            return retarget_failed(address, f'the rodata relocation at rodata+{entry_offset:#x} is not a word that points into this function (type {entry_kind})')
        resolved_rodata[entry_offset:entry_offset + 4] = ((word(entry_offset, rodata_data, 0) + address) & 0xFFFFFFFF).to_bytes(4, 'little')
    resolved_rodata = bytes(resolved_rodata)
    references = {}  # offset in the object's rodata -> the address retail's code loads it from
    printable = lambda blob: len(blob) >= 2 and all(32 <= byte < 127 or byte in (9, 10, 13) for byte in blob)
    table_words = {entry_offset for entry_offset, _, _ in table_entries}  # a relocated word is a jump table entry, never text (its low bytes can look like it)
    cstring = lambda blob, start: blob[start:blob.find(0, start)] if blob.find(0, start) >= 0 else None
    # trim_rodata cut the section at its last non-zero byte, so the NUL that ends the last literal is gone: the end of the section ends the string
    own_string = lambda start: rodata_data[start:rodata_data.find(0, start)] if rodata_data.find(0, start) >= 0 else rodata_data[start:]
    is_text = lambda start: start not in table_words and printable(own_string(start))
    patched = bytearray(open(object_path, 'rb').read())
    for index, (offset, kind, symbol) in enumerate(entries):
        if kind != 5 or symbol['st_shndx'] != rodata_index:
            continue
        low = next(((o, k) for o, k, s in entries[index + 1:] if k == 6 and s['st_shndx'] == rodata_index), None)
        if low is None:
            return retarget_failed(address, f'a hi relocation at text+{offset:#x} has no matching lo')
        retail_value = ((word(offset, retail, base) & 0xFFFF) << 16) + signed(word(low[0], retail, base) & 0xFFFF)
        object_value = ((word(offset, data, 0) & 0xFFFF) << 16) + signed(word(low[0], data, 0) & 0xFFFF)
        retail_at = FILE_OFFSET_OF_TEXT + retail_value - TEXT_START
        if not 0 <= object_value < len(rodata_data) or retail_at < 0:
            return retarget_failed(address, f'the load at text+{offset:#x} reaches rodata+{object_value:#x}, outside the object\'s {len(rodata_data):#x} bytes')
        if references.setdefault(object_value, retail_value) != retail_value:
            return retarget_failed(address, f'rodata+{object_value:#x} is loaded from both {references[object_value]:#x} and {retail_value:#x}')
        if is_text(object_value) and own_string(object_value) != cstring(retail, retail_at):
            return retarget_failed(address, f'the literal at rodata+{object_value:#x} ({rodata_data[object_value:object_value + 16]!r}) is not the string retail has at {retail_value:#x}')
        for at in (offset, low[0]):
            patched[text_offset + at:text_offset + at + 2] = retail[base + at:base + at + 2]
    object_starts, retail_starts = sorted(references), sorted(references.values())
    proved = []
    for object_value, retail_value in references.items():
        if is_text(object_value):
            text_length = len(own_string(object_value))
            retail_end_at = FILE_OFFSET_OF_TEXT + retail_value - TEXT_START + text_length
            proved.append((retail_value, text_length + (1 if retail[retail_end_at] == 0 else 0)))
            continue  # a string: compared above by its text
        object_end = next((start for start in object_starts if start > object_value), len(resolved_rodata))
        retail_end = next((start for start in retail_starts if start > retail_value), None)
        length = min(object_end - object_value, retail_end - retail_value) if retail_end is not None else object_end - object_value
        if object_value in table_words:  # a jump table is its relocated words: the alignment padding after it is not its own
            entries = 0
            while object_value + 4 * entries in table_words:
                entries += 1
            length = min(length, 4 * entries)
        retail_at = FILE_OFFSET_OF_TEXT + retail_value - TEXT_START
        if length < 4 or resolved_rodata[object_value:object_value + length] != retail[retail_at:retail_at + length]:
            return retarget_failed(address, f'the item at rodata+{object_value:#x} ({resolved_rodata[object_value:object_value + 8].hex()}) is not what retail has at {retail_value:#x} ({retail[retail_at:retail_at + 8].hex()}) over {length:#x} bytes')
        proved.append((retail_value, length))
    retarget_proved[address] = proved
    path = os.path.join(BUILD, 'retargeted', os.path.relpath(object_path, UNITS).replace(os.sep, '_'))
    os.makedirs(os.path.dirname(path), exist_ok=True)
    open(path, 'wb').write(patched)
    return path

@functools.lru_cache(maxsize=None)
def text_and_relocations(object_path):
    """(.text bytes, [(offset, relocation type, symbol name)]) of an object. definitions() asks for each undefined name of an object in turn,
    and parsing the object again for each one was a third of the time of a link: an object does not change during a run."""
    elf = elfmini.Elf.read(object_path)
    text = elf.section('.text')
    symbols = elf.symbols()
    return elf.data[text['offset']:text['offset'] + text['size']], [(offset, kind, symbols[index][0]) for offset, kind, index in elf.relocations('.rel.text')]

def derive_addresses(address, object_path, names):
    """Addresses of names the symbol table lacks, read from the retail instructions at their relocation sites: a jal
    gives its target, a lui/addiu or load pair its hi/lo halves; the addend the object carries is subtracted."""
    data, entries = text_and_relocations(object_path)
    base = FILE_OFFSET_OF_TEXT + address - TEXT_START
    word = lambda offset, blob, origin: int.from_bytes(blob[origin + offset:origin + offset + 4], 'little')
    found = {}
    for index, (offset, kind, name) in enumerate(entries):
        if name not in names:
            continue
        if kind == 4:  # R_MIPS_26
            value = ((word(offset, retail, base) & 0x3FFFFFF) << 2) - ((word(offset, data, 0) & 0x3FFFFFF) << 2)
        elif kind == 5:  # R_MIPS_HI16: pair it with the next LO16 of the same name
            low = next((o, k, n) for o, k, n in entries[index + 1:] if k == 6 and n == name) if any(k == 6 and n == name for _, k, n in entries[index + 1:]) else None
            if low is None:
                continue
            signed = lambda value: value - 0x10000 if value & 0x8000 else value
            retail_value = ((word(offset, retail, base) & 0xFFFF) << 16) + signed(word(low[0], retail, base) & 0xFFFF)
            object_value = ((word(offset, data, 0) & 0xFFFF) << 16) + signed(word(low[0], data, 0) & 0xFFFF)
            value = retail_value - object_value
        else:
            continue
        found.setdefault(name, set()).add(value & 0xFFFFFFFF)
    return {name: next(iter(values)) for name, values in found.items() if len(values) == 1}

candidates = {}
skipped = {}  # address -> why a matched function never became a candidate (written to skipped.tsv, read by check_unit.py)
manifest_addresses = set()
retargeted = set()  # addresses whose object keeps its rodata out of the image (retarget_rodata)  # address -> (object path, undefined names)
for row in tables.read_tsv(os.path.join('src', 'MANIFEST.tsv')):
    address_text, name, size, file, whole_file = row['address'], row['name'], row['size'], row['file'], row.get('whole_file') or ''
    address = int(address_text, 16)
    manifest_addresses.add(address)
    if whole_file:  # its whole file is its only source: no object of its own
        continue
    object_path = os.path.join(UNITS, file + '.o')
    if address not in by_address:
        skipped[address] = (name, 'not in the function registry')
        continue
    if not os.path.isfile(object_path):
        skipped[address] = (name, f'no object: {os.path.relpath(object_path)} did not compile')
        continue
    function = by_address[address]
    found = inspect(object_path)
    keep = (int(size) + 7) & ~7
    start = function_offset(object_path, name) if found is not None else 0
    if found is not None and found[0] > keep and keep <= function['end'] - address:
        object_path = trim_object(object_path, start, int(size), keep)
        found = inspect(object_path)
    if found is None or found[0] > function['end'] - address:
        skipped[address] = (name, 'object unreadable' if found is None else f"object code {found[0]:#x} bytes is larger than the function's {function['end'] - address:#x}")
        continue
    rodata_base = None
    if found[2]:
        object_path, rodata_size = trim_rodata(object_path)
        found = (found[0], found[1], rodata_size)
        rodata_base = derive_rodata_base(address, object_path)
        if rodata_base is None:
            object_path = retarget_rodata(address, object_path)
            if object_path is None:
                skipped[address] = (name, 'rodata: the hi/lo pairs disagree on a base and retarget_rodata gave up: ' + retarget_failures.get(address, 'no reason recorded'))
                continue
            retargeted.add(address)
            found = (found[0], found[1], 0)
        elif not RODATA_START <= rodata_base < RODATA_END:
            skipped[address] = (name, f'rodata base {rodata_base:#x} lies outside the rodata range')
            continue
    candidates[address] = (object_path, found[1], found[2], rodata_base)
# two functions can share a string (the later one's literal is the tail of the earlier one's): their rodata holes overlap, so the later
# object links like a string-only one whose rodata stays out of the image and whose literal addresses are the retail ones
holes_taken = []
for address in sorted(candidates, key=lambda a: candidates[a][3] or 0):
    object_path, names, size, base = candidates[address]
    if not size:
        continue
    if any(base < end and start < base + size for start, end in holes_taken):
        retargeted_path = retarget_rodata(address, object_path)
        if retargeted_path is None:
            skipped[address] = (by_address[address]['name'], 'rodata overlaps another object and retarget_rodata gave up: ' + retarget_failures.get(address, 'no reason recorded'))
            del candidates[address]
            continue
        retargeted.add(address)
        candidates[address] = (retargeted_path, names, 0, None)
    else:
        holes_taken.append((base, base + size))
print(f'{len(candidates)} of {len(functions)} functions have a usable object', flush=True)
with open(os.path.join(BUILD, 'skipped.tsv'), 'w') as handle:
    handle.write(''.join(f'{address:#X}\t{name}\t{reason}\n' for address, (name, reason) in sorted(skipped.items())))

# whole files (config/us/whole_files.tsv): one object per retail file, its unmatched functions included from Splat's assembly (INCLUDE_ASM).
# It is linked at the file's start and takes the whole range: neither the per-function objects nor the assembly of its functions are linked.
# A whole file whose object is missing, has another size or needs its own data is not linked: its functions come from assembly (their
# only source is the whole file, src/MANIFEST.tsv `whole_file`).
wholes = {}  # start -> (end, object path, undefined names)
retargeted_wholes = set()  # starts of whole files whose rodata stays out of the image (retarget_rodata), as for a function in `retargeted`
for start, end, file in whole_files():
    object_path = os.path.join(UNITS, file + '.o')
    by_name = set()
    found = inspect(object_path, by_name) if os.path.isfile(object_path) else None
    if start not in by_address or (end not in by_address and end != TEXT_END) or found is None or found[0] != end - start:
        print(f'whole file {file}: not linked ({"no object" if not os.path.isfile(object_path) else "range, size or own data"}), its functions come from assembly', flush=True)
        continue
    rodata_size, rodata_base = 0, None
    if found[2]:  # its own jump tables and literals: linked where retail has them, as a function's own rodata is
        object_path, rodata_size = trim_rodata(object_path)
        rodata_base = derive_rodata_base(start, object_path)
        if rodata_base is None or not RODATA_START <= rodata_base < RODATA_END:
            # no single base: retail keeps assembly functions' rodata between the file's own (docs/build/building.md "Whole files with
            # several rodata bases"). As for one function, the object's rodata stays out of the image and every item it reads is checked
            # against retail's bytes (retarget_rodata); the image keeps retail's rodata.
            retargeted_path = retarget_rodata(start, object_path)
            if retargeted_path is None:
                print(f'whole file {file}: not linked (no single base for its own rodata and retarget_rodata gave up: '
                      f'{retarget_failures.get(start, "no reason recorded")}), its functions come from assembly', flush=True)
                continue
            object_path, rodata_size, rodata_base = retargeted_path, 0, None
            retargeted_wholes.add(start)
    if by_name:
        object_path = link_whole_data(start, object_path, by_name)
    wholes[start] = (end, object_path, found[1], rodata_size, rodata_base, by_name)

# data files (config/us/data_files.tsv): an object whose .data (a .data piece) or .rodata (a .rodata piece: const globals) is retail's bytes at
# [start, end), linked there instead of the assembly piece.
# Unlike a function's own rodata it defines named globals (docs/contributing/exceptions.md "Game data defined in source"); a file whose
# bytes differ from retail is not linked (its range stays assembly).
data_files = {}  # start -> (end, object path, section)
data_list = os.path.join('config', 'us', 'data_files.tsv')
for line in (list(open(data_list))[1:] if os.path.isfile(data_list) else []):
    start_text, end_text, file = line.rstrip('\n').split('\t')
    start, end = int(start_text, 16), int(end_text, 16)
    object_path = os.path.join(UNITS, file + '.o')
    if not os.path.isfile(object_path):
        print(f'data file {file}: not linked (no object)', flush=True)
        continue
    with open(object_path, 'rb') as handle:
        elf = ELFFile(handle)
        data_section = elf.get_section_by_name('.data')
        section_name = '.data' if data_section is not None and data_section['sh_size'] else '.rodata'
        section = elf.get_section_by_name(section_name)
        content = section.data() if section is not None else b''
    # a word the object relocates (an address) is zero here and is resolved by the link: only the others are compared now, the whole range after it
    if len(content) < end - start or content[end - start:].strip(b'\0') or len(content) > end - start + 7:
        print(f'data file {file}: not linked (its {section_name} is {len(content):#x} bytes, retail\'s piece {end - start:#x})', flush=True)
        continue
    data_files[start] = (end, trim_data(object_path, end - start, section_name), section_name)

def in_whole(address, active):
    return any(start <= address < wholes[start][0] for start in active)

def assemble_run(run_lines, address):
    text = ''.join(header + run_lines)
    digest = hashlib.sha1(text.encode()).hexdigest()[:10]
    source = os.path.join(RUNS, f'run_{address:06X}_{digest}.s')
    object_path = source[:-2] + '.o'
    if not os.path.exists(object_path):
        open(source, 'w').write(text)
        subprocess.check_call([BINUTILS + '-as', '-EL', '-march=r5900', '-mabi=eabi', '-G0', '-no-pad-sections',
                               '-I', 'include', '-I', os.path.join(SPLAT, 'asm'), '-o', object_path, source])
    return object_path

def link(swapped, active):
    # contiguous assembly functions form a run
    runs, current, last_unit = [], None, None
    for function in functions:
        if function['address'] in swapped or in_whole(function['address'], active):
            current = None
            continue
        if current is None or function['unit'] != last_unit:
            current = (function['address'], [])
            runs.append(current)
        last_unit = function['unit']
        current[1].extend(function['lines'])
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        run_objects = list(pool.map(lambda run: assemble_run(run[1], run[0]), runs))
    placed = [(address, path) for (address, _), path in zip(runs, run_objects)]
    placed += [(address, candidates[address][0]) for address in swapped]
    placed += [(start, wholes[start][1]) for start in active]
    defined = {function['name'] for function in functions if function['address'] not in swapped and not in_whole(function['address'], active)}
    return placed, defined

derived = {}

def definitions(swapped, active, defined):
    lines = []
    seen = set()
    for address in sorted(swapped) + [function['address'] for function in functions if in_whole(function['address'], active)]:
        name = by_address[address]['name']
        lines.append(f'{name} = 0x{address:X};')
        seen.add(name)
    objects = [(address, candidates[address][0], candidates[address][1]) for address in swapped] + [(start, wholes[start][1], wholes[start][2]) for start in active]
    for address, object_path, names in objects:
        for name in names:
            if name in seen or name in defined:
                continue
            seen.add(name)
            match = ADDRESS_NAME.match(name)
            if match:
                lines.append(f'{name} = 0x{match.group(2)};')
            elif name in symbols:
                lines.append(f'{name} = 0x{symbols[name]:X};')
            else:
                derived.setdefault(name, derive_addresses(address, object_path, {name}).get(name))
                if derived[name] is not None:
                    lines.append(f'{name} = 0x{derived[name]:X};')
    for start in sorted(active):  # a whole file's own objects, at the address their names give (link_whole_data)
        lines += [f'{name} = 0x{ADDRESS_NAME.match(name).group(2)};' for name in sorted(wholes[start][5]) if name not in seen]
    lines += [line.rstrip('\n') for line in open(os.path.join(SPLAT, 'undefined_syms_auto.txt'))]
    return lines

def assemble_piece(name, start):
    stem = os.path.join(BUILD, 'data', f'{start:06X}_asm')
    source = os.path.join(SPLAT, 'asm', 'data', f"{name}.{name.split('/')[0]}.s")
    piece_sources[stem + '.o'] = source
    subprocess.check_call([BINUTILS + '-as', '-EL', '-march=r5900', '-mabi=eabi', '-G0', '-no-pad-sections',
                           '-I', 'include', '-I', os.path.join(SPLAT, 'asm'), '-o', stem + '.o', source])
    return stem + '.o'

PROVIDED_NAME = re.compile(r'^[A-Za-z]{1,6}_([0-9A-F]{8})$')  # D_002A4E80, jtbl_002A4160

def piece_definitions(pieces):
    """PROVIDE lines for the names the assembly refers to that no object defines (an address inside a raw piece, a symbol of the
    retail's code): the address comes from the name or from Splat's symbol list. PROVIDE only defines a name that is referenced
    and still undefined, so it never clashes with a label of the per-symbol data."""
    lines = []
    for name in sorted(referenced_names):
        match = PROVIDED_NAME.match(name)
        if match:
            lines.append(f'PROVIDE({name} = 0x{match.group(1)});')
        elif name in symbols:
            lines.append(f'PROVIDE({name} = 0x{symbols[name]:X});')
    return lines

referenced_names = set()
for directory, _, files in os.walk(os.path.join(SPLAT, 'asm')):
    for file in files:
        if file.endswith('.s'):
            referenced_names.update(re.findall(r'[A-Za-z_][A-Za-z0-9_]*', open(os.path.join(directory, file)).read()))
# A name our own C sources refer to (a typed table pointing into a rodata piece that splat gave no label: D_002A3268, inside the movie
# records) has no definition the linker can see either (every object's symbols are local), so it would resolve to 0. Providing it is
# harmless when an object does define it: PROVIDE only defines a name that is referenced and still undefined.
for directory, _, files in os.walk(os.path.join(ROOT, 'src')):
    for file in files:
        if file.endswith(('.c', '.cpp')):
            referenced_names.update(re.findall(r'\b[A-Za-z]{1,6}_[0-9A-F]{8}\b', open(os.path.join(directory, file), encoding='utf-8', errors='replace').read()))
piece_sources = {}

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

LINK_RUNS = os.cpu_count() or 4

def build(swapped, active, raw_pieces):
    started = time.time()
    placed, defined = link(swapped, active)
    t_runs = time.time() - started
    statements = [(f'    .t_{address:06X} 0x{address:X} : SUBALIGN(1) {{ */{os.path.basename(path)}(.text) }}', path) for address, path in sorted(placed)]
    statements += [(f'    .nl_{address:06X} 0x0 (NOLOAD) : SUBALIGN(1) {{ */{os.path.basename(candidates[address][0])}(.rodata) }}', candidates[address][0])
                   for address in sorted(swapped & retargeted)]
    statements += [(f'    .nl_{start:06X} 0x0 (NOLOAD) : SUBALIGN(1) {{ */{os.path.basename(wholes[start][1])}(.rodata) }}', wholes[start][1])
                   for start in sorted(active & retargeted_wholes)]
    statements += [(f'    .nb_{start:06X} 0x0 (NOLOAD) : SUBALIGN(1) {{ */{os.path.basename(wholes[start][1])}(.bss .sbss) }}', wholes[start][1])
                   for start in sorted(active) if wholes[start][5]]
    # rodata and data are linked as pieces (config/us/pieces.tsv); a function's own rodata goes where the retail image
    # has it, so the pieces are cut around those holes
    holes = sorted([(candidates[address][3], candidates[address][3] + candidates[address][2], address)
                    for address in swapped if candidates[address][2]] +
                   [(wholes[start][4], wholes[start][4] + wholes[start][3], start) for start in active if wholes[start][3]] +
                   [(start, data_files[start][0], start) for start in data_files])
    for (_, previous_end, _), (next_start, _, address) in zip(holes, holes[1:]):
        if next_start < previous_end:
            raise SystemExit(f'rodata of {address:#X} overlaps another one')
    cuts = {RODATA_START, region_end} | set(piece_starts)
    for hole_start, hole_end, _ in holes:
        cuts |= {hole_start, hole_end}
    cuts = sorted(cut for cut in cuts if RODATA_START <= cut <= region_end)
    inside_hole = lambda address: any(hole_start <= address < hole_end for hole_start, hole_end, _ in holes)
    jobs = [(a, b) for a, b in zip(cuts, cuts[1:]) if not inside_hole(a)]
    def wrap(job):
        a, b = job
        name = piece_ranges.get((a, b))
        if name and name not in raw_pieces:
            return a, assemble_piece(name, a), '.' + name.split('/')[0]
        stem = os.path.join(BUILD, 'data', f'{a:06X}_{hashlib.sha1(region[a - RODATA_START:b - RODATA_START]).hexdigest()[:8]}')
        if not os.path.exists(stem + '.o'):
            open(stem + '.bin', 'wb').write(region[a - RODATA_START:b - RODATA_START])
            symbol = f'D_{a:08X}' if a in piece_starts else f'data_piece_{a:06X}'
            subprocess.run(f'printf \'.section .data, "aw"\\n.global {symbol}\\n{symbol}:\\n.incbin "{stem}.bin"\\n\' | {BINUTILS}-as -EL -march=r5900 -o {stem}.o -',
                           shell=True, check=True)
        return a, stem + '.o', '.data'
    started = time.time()
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        pieces = list(pool.map(wrap, jobs))
    t_pieces = time.time() - started
    pieces += [(start, data_files[start][1], data_files[start][2]) if start in data_files else
               (start, (wholes[address][1] if address in active else candidates[address][0]), '.rodata') for start, _, address in holes]
    statements += [(f'    .{"dd" if piece[0] in data_files and piece[1] == data_files[piece[0]][1] else "ro"}_{piece[0]:06X} 0x{piece[0]:X} : SUBALIGN(1) {{ */{os.path.basename(piece[1])}({piece[2]}) }}', piece[1])
                   for piece in sorted(pieces)]
    tail = [line.rstrip('\n') for line in open(os.path.join('config', 'us', 'image.ld'))
            if not line.lstrip().startswith(('SECTIONS', '. = 0x100000', '.text', '}', '. = 0x262380', '.rodata', '. = 0x2ac880', '.data'))]
    extra_objects = [os.path.join(BUILD, f'{name}.o') for name in ('vutext', 'irx_gap', 'irx')]
    trailer = definitions(swapped, active, defined) + piece_definitions(pieces)
    # link.ld stays the whole script (make_objdiff.py reads it); the link itself runs in chunks (chunk_groups)
    script = ['SECTIONS {'] + [line for line, _ in statements] + tail + ['}'] + trailer
    open(os.path.join(BUILD, 'link.ld'), 'w').write('\n'.join(script) + '\n')
    discard = [line for line in tail if '/DISCARD/' in line]
    jobs = [(f'chunk{index}', [statements[position] for position in chunk]) for index, chunk in enumerate(chunk_groups(statements, LINK_RUNS))]
    jobs.append(('tail', [(line, None) for line in tail]))
    def link_chunk(job):
        name, chunk = job
        body = [line for line, _ in chunk] if name != 'tail' else [line for line, _ in chunk]
        paths = list(dict.fromkeys([path for _, path in chunk if path] + (extra_objects if name == 'tail' else [])))
        script_path, elf_path = os.path.join(BUILD, f'{name}.ld'), os.path.join(BUILD, f'{name}.elf')
        lines = ['SECTIONS {'] + body + ([] if name == 'tail' else discard) + ['}'] + trailer
        open(script_path, 'w').write('\n'.join(lines) + '\n')
        subprocess.check_call([BINUTILS + '-ld', '-EL', '-T', script_path, '-o', elf_path, *paths, '--no-warn-mismatch', '--unresolved-symbols=ignore-all'])
        return elf_path
    started = time.time()
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        elf_paths = list(pool.map(link_chunk, jobs))
    t_ld = time.time() - started
    image_bytes, sizes = bytearray(), {}
    for elf_path in elf_paths:
        sections, data = loaded_sections(elf_path)
        for section_name, address, offset, size in sections:
            if not TEXT_START <= address:
                continue
            end = address - TEXT_START + size
            if len(image_bytes) < end:
                image_bytes.extend(b'\0' * (end - len(image_bytes)))
            image_bytes[address - TEXT_START:end] = data[offset:offset + size]
            sizes[section_name] = size
    with open(os.path.join(BUILD, 'image.bin'), 'wb') as handle:
        handle.write(image_bytes)
    zero_credited = []  # zero-initialised objects of the active whole files that retail keeps as zeros in .rodata (zero_objects.py)
    for start in sorted(active):
        names = {name for name in wholes[start][5] if ADDRESS_NAME.match(name)}
        if not names:
            continue
        with open(wholes[start][1], 'rb') as handle:
            elf = ELFFile(handle)
            sections = {index: section.name for index, section in enumerate(elf.iter_sections())}
            symbols = [(int(ADDRESS_NAME.match(symbol.name).group(2), 16), symbol['st_size'], sections.get(symbol['st_shndx'], ''))
                       for symbol in elf.get_section_by_name('.symtab').iter_symbols() if symbol.name in names]
        zero_credited += zero_objects.zero_ranges(symbols, lambda address, size: retail[FILE_OFFSET_OF_TEXT + address - TEXT_START:FILE_OFFSET_OF_TEXT + address - TEXT_START + size],
                                                  RODATA_START, RODATA_END)
    with open(os.path.join(BUILD, 'proved_rodata.json'), 'w') as handle:  # item ranges of the active retargeted whole files, proved equal to retail: make_objdiff.py counts them as matched data
        json.dump(sorted({tuple(item) for item in (item for start in active & retargeted_wholes for item in retarget_proved.get(start, []))} | set(zero_credited)), handle)
    with open(os.path.join(BUILD, 'sections.json'), 'w') as handle:  # the sizes of the `.ro_` and `.dd_` sections: make_objdiff.py reads their bytes from image.bin
        json.dump({name: size for name, size in sizes.items() if name.startswith(('.ro_', '.dd_'))}, handle)
    print(f'build: runs {t_runs:.1f}s, pieces {t_pieces:.1f}s, ld {t_ld:.1f}s ({len(jobs)} chunks)', flush=True)
    return bytes(image_bytes), {piece[0] for piece in pieces if piece[1].endswith('_asm.o')}

# every range a compiled object may own in .rodata (a function's or a whole file's literals and jump tables): make_data_files.py --section rodata
# leaves these to their objects. A data file that overlaps one anyway is not linked (its range stays assembly).
owned = sorted([(candidates[address][3], candidates[address][3] + candidates[address][2]) for address in candidates if candidates[address][2]] +
               [(wholes[start][4], wholes[start][4] + wholes[start][3]) for start in wholes if wholes[start][3]])
with open(os.path.join(BUILD, 'owned_rodata.tsv'), 'w') as handle:
    handle.write('start\tend\n' + ''.join(f'{low:#X}\t{high:#X}\n' for low, high in owned))
for start in sorted(data_files):
    if any(low < data_files[start][0] and start < high for low, high in owned):
        print(f'data file at {start:#X}: not linked (it overlaps the rodata of a compiled object)', flush=True)
        del data_files[start]
active = set(wholes)
swapped = {address for address in candidates if not in_whole(address, active)}
differences = {}
raw_pieces = set()
# The first attempt used to fail the same way on every run (a function whose rodata differs, a piece that has to stay raw) and the whole link ran
# a second time without it: two ld runs of about 27 s each. The last settled run's fallbacks are put in place before the first attempt now;
# the loop still checks everything that is linked, so a new difference is found and handled as before. A function that was held back and
# would pass now is not re-tested: run with --fresh to test them all (a gate run for a release should).
SEED = os.path.join(BUILD, 'seed.json')
pristine_swapped, pristine_active, pristine_data = set(swapped), set(active), set(data_files)
if '--fresh' not in sys.argv and os.path.isfile(SEED):
    seed = json.load(open(SEED))
    held_functions = {address for address in seed['functions'] if address in swapped}
    held_wholes = {start for start in seed['wholes'] if start in active}
    swapped -= held_functions
    for start in held_wholes:
        active.discard(start)
        swapped |= {address for address in candidates if start <= address < wholes[start][0]}
    raw_pieces |= {name for name in seed['pieces'] if name in piece_ranges.values()}
    for start in [start for start in seed['data'] if start in data_files]:
        del data_files[start]
    print(f"seeded from the last run: {len(held_functions)} functions, {len(held_wholes)} whole files, {len(raw_pieces)} pieces and {len(seed['data'])} data files "
          'held back (--fresh tests them again)', flush=True)
for attempt in range(1, 12):
    image, asm_pieces = build(swapped, active, raw_pieces)
    failing = set()
    failing_wholes = set()
    for start in active:
        end = wholes[start][0]
        actual, expected = image[start - TEXT_START:end - TEXT_START], retail[FILE_OFFSET_OF_TEXT + start - TEXT_START:FILE_OFFSET_OF_TEXT + end - TEXT_START]
        ro_size, ro_base = wholes[start][3], wholes[start][4]
        rodata_ok = not ro_size or image[ro_base - TEXT_START:ro_base - TEXT_START + ro_size] == retail[FILE_OFFSET_OF_TEXT + ro_base - TEXT_START:FILE_OFFSET_OF_TEXT + ro_base - TEXT_START + ro_size]
        if actual != expected or not rodata_ok:
            failing_wholes.add(start)
            first = next((k for k in range(0, len(expected), 4) if actual[k:k + 4] != expected[k:k + 4]), 0)
            print(f'whole file at {start:#X}: bytes differ at {start + first:#X}, its functions come from assembly', flush=True)
    bad_pieces = {piece_ranges[(start, end)] for start in asm_pieces for end in [start + next(size for _, begin, size in piece_list if begin == start)]
                  if image[start - TEXT_START:end - TEXT_START] != region[start - RODATA_START:end - RODATA_START]}
    raw_pieces |= bad_pieces
    failing_data = {start for start, (end, _, _) in data_files.items()
                    if image[start - TEXT_START:end - TEXT_START] != retail[FILE_OFFSET_OF_TEXT + start - TEXT_START:FILE_OFFSET_OF_TEXT + end - TEXT_START]}
    for start in sorted(failing_data):
        actual, expected = image[start - TEXT_START:data_files[start][0] - TEXT_START], retail[FILE_OFFSET_OF_TEXT + start - TEXT_START:FILE_OFFSET_OF_TEXT + data_files[start][0] - TEXT_START]
        first = next((k for k in range(0, len(expected), 4) if actual[k:k + 4] != expected[k:k + 4]), 0)
        print(f'data file at {start:#X}: bytes differ at {start + first:#X}, its range comes from assembly', flush=True)
        del data_files[start]
    for address in swapped:
        end = by_address[address]['end']
        expected = retail[FILE_OFFSET_OF_TEXT + address - TEXT_START:FILE_OFFSET_OF_TEXT + end - TEXT_START]
        if image[address - TEXT_START:end - TEXT_START] != expected:
            failing.add(address)
            if attempt == 1:
                actual = image[address - TEXT_START:end - TEXT_START]
                differences[address] = next((f'bytes differ at +{k:#x}' for k in range(0, min(len(actual), len(expected)), 4) if actual[k:k + 4] != expected[k:k + 4]), 'bytes differ')
        elif candidates[address][2]:
            start = candidates[address][3]
            retail_ro = retail[FILE_OFFSET_OF_TEXT + start - TEXT_START:FILE_OFFSET_OF_TEXT + start - TEXT_START + candidates[address][2]]
            if image[start - TEXT_START:start - TEXT_START + candidates[address][2]] != retail_ro:
                failing.add(address)
    print(f'attempt {attempt}: {len(swapped)} swapped, {len(failing)} differ; {len(active) - len(failing_wholes)} of {len(active)} whole files; '
          f'{len(asm_pieces) - len(bad_pieces)} pieces from assembly, {len(bad_pieces)} differ', flush=True)
    if not failing and not bad_pieces and not failing_wholes and not failing_data:
        break
    for start in failing_wholes:
        active.discard(start)
        swapped |= {address for address in candidates if start <= address < wholes[start][0]}
    if attempt == 1:
        defined_names = {function['name'] for function in functions} | set(symbols)
        with open(os.path.join(BUILD, 'fallbacks.tsv'), 'w') as handle:
            for address in sorted(failing):
                missing = sorted(name for name in candidates[address][1] if name not in defined_names and not ADDRESS_NAME.match(name))
                handle.write(f"{address:#X}\t{by_address[address]['name']}\t{'unresolved: ' + ' '.join(missing[:4]) if missing else differences.get(address, 'rodata differs')}\n")
    swapped -= failing
else:
    sys.exit('did not settle')
with open(SEED, 'w') as handle:
    json.dump({'functions': sorted(pristine_swapped - swapped), 'wholes': sorted(pristine_active - active), 'pieces': sorted(raw_pieces),
               'data': sorted(pristine_data - set(data_files))}, handle)
from_whole = {address for address in manifest_addresses if address in by_address and in_whole(address, active)}  # matched C linked through a whole file
with open(os.path.join('config', 'us', 'swapped.tsv'), 'w') as handle:
    for address in sorted(swapped | from_whole):
        handle.write(f"{address:#X}\t{by_address[address]['name']}\n")
with open(os.path.join(BUILD, 'whole_files.tsv'), 'w') as handle:  # read by scripts/check_unit.py
    handle.write('start\tend\tfile\tlinked\n')
    for start, end, file in whole_files():
        handle.write(f"{start:#X}\t{end:#X}\t{file}\t{'whole' if start in active else 'assembly'}\n")
with open(os.path.join(BUILD, 'derived.tsv'), 'w') as handle:
    for name, address in sorted(derived.items()):
        if address is not None:
            handle.write(f'{name}\t{address:#X}\n')
print(f'{len(swapped | from_whole)} functions come from C ({len(from_whole)} through {len(active)} whole files), {len(functions) - len(swapped | from_whole)} from assembly')
