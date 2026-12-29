#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""make_objdiff.py: objdiff.json and the objects it compares, then progress/us/report.json.

Per module unit (build/splat/asm/<unit>.s): the target object is that assembly assembled (the retail code); the base
object links the unit's compiled functions from src/ (`ld -r`), with their symbols renamed to the names the assembly
uses (function labels, D_<address> for data) so objdiff pairs functions and relocations by name. A function inside a whole file
(config/us/whole_files.tsv) has no object of its own: it is cut out of the whole file's object at its offset (address = start of the range
+ symbol value). A unit without C gets an empty base object. Needs `make elf` (build/image/derived.tsv, build/units) and tools/objdiff/objdiff-cli."""
import bisect
import concurrent.futures
import csv
import json
import os
import re
import subprocess
import sys

from elftools.elf.elffile import ELFFile

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
os.chdir(ROOT)
sys.path.insert(0, os.path.join(ROOT, 'scripts', 'build'))
from asm_units import read_units, whole_files  # noqa: E402
import make_whole_files  # noqa: E402
sys.path.insert(0, os.path.join(ROOT, 'scripts'))
import tables  # noqa: E402

BINUTILS = os.path.join('tools', 'binutils-mips-ps2-decompals', 'mips-ps2-decompals')
OBJDIFF = os.path.join('tools', 'objdiff', 'objdiff-cli')
EXPECTED, BASE = os.path.join('build', 'objdiff', 'expected'), os.path.join('build', 'objdiff', 'base')

header, functions = read_units('build/splat')
CATEGORY_CONFIG = json.load(open(os.path.join('config', 'us', 'categories.json')))
module_entries = sorted((int(row['sly2_entry'], 16), row['module']) for row in csv.DictReader(open(os.path.join('config', 'recovered', 'modules.tsv')), delimiter='\t'))
entry_addresses = [address for address, _ in module_entries]

def module_at(address):
    """The module (modules.tsv) of the function at or before the address."""
    return module_entries[max(bisect.bisect_right(entry_addresses, address) - 1, 0)][1]

def subsystem_of(index):
    """Subsystem category of the module entry at `index`: by its first Sly 1 file; a Sly 2-only run takes the one of the run before it."""
    while index >= 0:
        module = module_entries[index][1]
        if module in CATEGORY_CONFIG.get('modules', {}):
            return CATEGORY_CONFIG['modules'][module]
        if module != 'sdk' and not module.startswith('new_'):
            token = module.split('+')[0]
            return CATEGORY_CONFIG['files'].get(token) or CATEGORY_CONFIG['files'].get(module.split('+')[-1])
        index -= 1
    return None

def categories_of(unit):
    """Category ids of a unit: origin (sdk / sly1 / new), game code unless SDK, and the subsystem."""
    address = units[unit][0]['address']
    module = module_at(address)
    if module == 'sdk':
        return ['sdk']
    ids = ['game', 'new' if module.startswith('new_') else 'sly1']
    subsystem = subsystem_of(max(bisect.bisect_right(entry_addresses, address) - 1, 0))
    return ids + ([subsystem] if subsystem else [])
function_name = {function['address']: function['name'] for function in functions}
units = {}
for function in functions:
    units.setdefault(function['unit'], []).append(function)

# address -> the name the assembly uses for data (Splat's undefined symbols), and derived addresses of unknown names
data_name, symbols = {}, {}
for line in open('build/splat/undefined_syms_auto.txt'):
    match = re.match(r'(\S+) = (0x[0-9A-Fa-f]+);', line)
    if match:
        data_name.setdefault(int(match.group(2), 16), match.group(1))
for name, address in tables.renamed_globals().items():  # Splat writes these by name, not among its undefined symbols
    data_name[address] = name
for name, address, _ in tables.symbol_entries('config/us/symbol_addrs.txt'):
    symbols[name] = address
for line in open('build/image/derived.tsv'):
    name, address = line.rstrip('\n').split('\t')
    symbols.setdefault(name, int(address, 16))

def target_name(name):
    """The name the assembly uses for the same thing as the object's undefined `name`."""
    address = tables.global_address(name)
    if address is None:
        address = symbols.get(name)
    if address is None:
        return None
    return function_name.get(address) or data_name.get(address) or f'D_{address:08X}'

def run(command):
    result = subprocess.run(command, capture_output=True, text=True)
    if result.returncode:
        sys.exit(' '.join(command[:3]) + ' failed: ' + result.stderr.strip())

matched_rows = tables.read_tsv('src/MANIFEST.tsv')
manifest = {int(row['address'], 16): row['file'] for row in matched_rows}
# a function inside a whole file (src/MANIFEST.tsv `whole_file`) is read from that file's object: start of the range + symbol offset
whole_start = {file: start for start, _, file in whole_files()}
in_whole = {int(row['address'], 16): (row['whole_file'], whole_start[row['whole_file']]) for row in matched_rows
            if (row.get('whole_file') or '') in whole_start}
drafts = {int(row['address'], 16): row['file'] for row in tables.read_tsv('nonmatching/MANIFEST.tsv')}
manifest_size = {int(row['address'], 16): int(row['size']) for row in matched_rows}

def unit_source(unit):
    """The unit's assembly from asm_units' chunks (cut at the matched functions' bounds), each function with a `.size` of its own."""
    lines = list(header)
    for function in units[unit]:
        body = [line for line in function['lines'] if not line.startswith('.size ')] if function['address'] in manifest_size else function['lines']
        lines += body
        if not any(line.startswith('.size ') for line in body):
            lines.append(f".size {function['name']}, {manifest_size.get(function['address'], function['end'] - function['address'])}\n")
    return ''.join(lines)

import functools  # noqa: E402
import hashlib  # noqa: E402


@functools.lru_cache(maxsize=None)
def file_digest(path):
    """sha1 of a file's bytes ('' when it does not exist)."""
    if not os.path.isfile(path):
        return ''
    with open(path, 'rb') as handle:
        return hashlib.sha1(handle.read()).hexdigest()


def global_digest():
    """What every unit's objects depend on besides its own inputs: the symbol names the renames come from, the manifests that decide which
    object stands for a function, and this script."""
    digest = hashlib.sha1()
    for path in ('build/splat/undefined_syms_auto.txt', 'config/us/symbol_addrs.txt', 'build/image/derived.tsv', 'src/MANIFEST.tsv',
                 'nonmatching/MANIFEST.tsv', os.path.abspath(__file__)):
        digest.update(file_digest(path).encode())
    return digest.hexdigest()


GLOBAL_DIGEST = global_digest()


def up_to_date(destination, key):
    """True when `destination` exists and was made for exactly `key` (its sidecar .key file): the unit is then not built again."""
    sidecar = destination + '.key'
    return os.path.isfile(destination) and os.path.isfile(sidecar) and open(sidecar).read() == key


def stamp(destination, key):
    with open(destination + '.key', 'w') as handle:
        handle.write(key)


def base_key(unit):
    """The key of a unit's base object: the objects that stand for its functions (their bytes), which of them are cut out of a whole file or
    trimmed, and the global digest. The selection mirrors build_base."""
    digest = hashlib.sha1(GLOBAL_DIGEST.encode())
    for function in units[unit]:
        address = function['address']
        if address in in_whole:
            file, start = in_whole[address]
            digest.update(f"w {address} {start} {file_digest(os.path.join('build', 'units', file + '.o'))}\n".encode())
            continue
        file = manifest.get(address)
        path = os.path.join('build', 'units', file + '.o') if file else None
        if not file and address in drafts:
            file = drafts[address]
            path = os.path.join('build', 'nonmatching', file + '.o')
        trimmed = os.path.join('build', 'image', 'trimmed', file.replace(os.sep, '_').replace('/', '_') + '.o') if file and address in manifest else None
        if trimmed and os.path.isfile(trimmed):
            path = trimmed
        digest.update(f"f {address} {function['name']} {path} {file_digest(path) if path else ''}\n".encode())
    return digest.hexdigest()


def assemble_target(unit):
    destination = os.path.join(EXPECTED, unit + '.o')
    os.makedirs(os.path.dirname(destination), exist_ok=True)
    source = destination[:-2] + '.s'
    text = unit_source(unit)
    key = hashlib.sha1((GLOBAL_DIGEST + text).encode()).hexdigest()
    if up_to_date(destination, key):
        return
    open(source, 'w').write(text)
    run([BINUTILS + '-as', '-EL', '-march=r5900', '-mabi=eabi', '-G0', '-no-pad-sections', '-I', 'include',
         '-I', os.path.join('build', 'splat', 'asm'), '-o', destination, source])
    stamp(destination, key)

def whole_part(function):
    """The base part of a function inside a whole file: the function cut out of the whole object (make_whole_files.cut_function), its
    symbol and the functions of the file it calls renamed to the names the assembly uses (their address is the file's start plus their
    offset in the object), or None when the object is missing."""
    file, start = in_whole[function['address']]
    whole_object = os.path.join('build', 'units', file + '.o')
    if not os.path.isfile(whole_object):
        return None
    cut = os.path.join(BASE, 'parts', f"whole_{function['address']:06X}.o")
    cut, outside = make_whole_files.cut_function(whole_object, function['address'] - start, cut)
    renames = {}
    with open(cut, 'rb') as handle:
        elf = ELFFile(handle)
        for symbol in elf.get_section_by_name('.symtab').iter_symbols():
            if symbol['st_shndx'] == 1 and symbol['st_info']['type'] == 'STT_FUNC' and function['name'] not in renames.values():
                renames[symbol.name] = function['name']
            elif symbol['st_shndx'] == 'SHN_UNDEF' and symbol.name:
                target = function_name.get(start + outside[symbol.name]) if symbol.name in outside else target_name(symbol.name)
                if target and target != symbol.name and target not in renames.values():
                    renames[symbol.name] = target
    renamed_path = cut[:-2] + '.renamed.o'
    open(cut + '.syms', 'w').write(''.join(f'{old} {new}\n' for old, new in renames.items()))
    run([BINUTILS + '-objcopy', '--redefine-syms', cut + '.syms', cut, renamed_path])
    return renamed_path

def align_sizes(path, unit):
    """Gives each matched function of the base object the size its target has, where the two differ only by zero words (`nop` padding the
    assembler counted on one side only). Without this objdiff scores a function the byte gate proved below 100%. A difference that holds
    anything but zeros is left alone."""
    wanted = {function['name']: manifest_size[function['address']] for function in units[unit] if function['address'] in manifest_size}
    patches = []
    with open(path, 'rb') as handle:
        elf = ELFFile(handle)
        table = elf.get_section_by_name('.symtab')
        for index, symbol in enumerate(table.iter_symbols()):
            size = wanted.get(symbol.name)
            if size is None or symbol['st_info']['type'] != 'STT_FUNC' or not isinstance(symbol['st_shndx'], int) or symbol['st_size'] == size:
                continue
            data = elf.get_section(symbol['st_shndx']).data()
            low, high = sorted((symbol['st_size'], size))
            extra = data[symbol['st_value'] + low:symbol['st_value'] + high]
            if len(extra) == high - low and not any(extra):
                patches.append((table['sh_offset'] + index * table['sh_entsize'] + 8, size))  # Elf32_Sym.st_size
    with open(path, 'r+b') as handle:
        for offset, size in patches:
            handle.seek(offset)
            handle.write(size.to_bytes(4, 'little'))


def build_base(unit):
    destination = os.path.join(BASE, unit + '.o')
    os.makedirs(os.path.dirname(destination), exist_ok=True)
    key = base_key(unit)
    if up_to_date(destination, key):
        return
    renamed = []
    for function in units[unit]:
        if function['address'] in in_whole:
            part = whole_part(function)
            if part:
                renamed.append(part)
            continue
        file = manifest.get(function['address'])
        path = os.path.join('build', 'units', file + '.o') if file else None
        if not file and function['address'] in drafts:  # a source that compiles but does not match: objdiff counts the partial work
            file = drafts[function['address']]
            path = os.path.join('build', 'nonmatching', file + '.o')
        trimmed = os.path.join('build', 'image', 'trimmed', file.replace(os.sep, '_').replace('/', '_') + '.o') if function['address'] in manifest else None
        if trimmed and os.path.isfile(trimmed):
            path = trimmed
        if not path or not os.path.isfile(path):
            continue
        with open(path, 'rb') as handle:
            elf = ELFFile(handle)
            text_index = elf.get_section_index('.text')
            renames = {}
            for symbol in elf.get_section_by_name('.symtab').iter_symbols():
                if symbol['st_shndx'] == text_index and symbol['st_info']['type'] == 'STT_FUNC' and function['name'] not in renames.values():
                    renames[symbol.name] = function['name']
                elif symbol['st_shndx'] == 'SHN_UNDEF' and symbol.name:
                    target = target_name(symbol.name)
                    if target and target != symbol.name and target not in renames.values():
                        renames[symbol.name] = target
        renamed_path = os.path.join(BASE, 'parts', os.path.basename(path))
        os.makedirs(os.path.dirname(renamed_path), exist_ok=True)
        rename_file = renamed_path + '.syms'
        open(rename_file, 'w').write(''.join(f'{old} {new}\n' for old, new in renames.items()))
        run([BINUTILS + '-objcopy', '--redefine-syms', rename_file, '-R', '.mdebug', path, renamed_path])
        renamed.append(renamed_path)
    if renamed:
        run([BINUTILS + '-ld', '-EL', '-r', '--no-warn-mismatch', '-o', destination, *renamed])
        align_sizes(destination, unit)
    else:
        run(f'printf \'.section .text, "ax"\\n\' | {BINUTILS}-as -EL -march=r5900 -o {destination} -'.split() if False else ['sh', '-c', f'printf \'.section .text, "ax"\\n\' | {BINUTILS}-as -EL -march=r5900 -o {destination} -'])
    stamp(destination, key)

with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
    list(pool.map(assemble_target, units))
    list(pool.map(build_base, units))

# Data units: one per retail data section, sized from the retail image. The target holds the section as object symbols; the base holds
# the rodata that compiled C objects own (their own jump tables and literals, linked where retail has them: the .ro_<address> sections of the
# linked image), so those ranges count as matched data and the rest stays unmatched until C owns it. Only sizes and percentages
# reach the report, never the bytes.
DATA_SECTIONS = [('rodata', '.rodata'), ('data', '.data'), ('vutext', '.vutext'), ('irx', '.irx')]
data_units = []
import original_data  # noqa: E402  (scripts/build)
ORIGINAL_DATA = original_data.read(os.path.join('config', 'us', 'original_data.tsv'))

def owned_rodata(kind='rodata'):
    """[(address, bytes)] of the rodata that compiled C objects own: the `.ro_<address>` sections of the linked image (build/image/image.bin)
    that link.ld fills from an object rather than from the assembly pieces (kind 'data': the `.dd_<address>` sections of the data files, config/us/data_files.tsv).
    The bytes are the linked ones, with a jump table's relocations resolved."""
    pattern = re.compile(r'(\S+) (0x[0-9A-Fa-f]+) .*\{ \*/(\S+?)\(\.rodata\) \}' if kind == 'rodata' else r'(\.dd_\S+) (0x[0-9A-Fa-f]+) .*\{ \*/(\S+?)\(\.data\) \}')
    labels = {}
    for line in open(os.path.join('build', 'image', 'link.ld')):
        match = pattern.match(line.strip())
        if match and '_asm.o' not in match.group(3) and 'NOLOAD' not in line:
            labels[match.group(1)] = int(match.group(2), 16)
    found = []
    # the linked bytes of those sections: link_image.py writes build/image/image.bin and the section sizes (it links in chunks, no single image.elf)
    with open(os.path.join('build', 'image', 'sections.json')) as handle:
        sizes = json.load(handle)
    with open(os.path.join('build', 'image', 'image.bin'), 'rb') as handle:
        image_bytes = handle.read()
    for label, address in labels.items():
        size = sizes.get(label)
        if size:
            found.append((address, image_bytes[address - 0x100000:address - 0x100000 + size]))
    if kind == 'rodata':
        # the items of a whole file with several rodata bases (link_image.py retarget_rodata): its object's rodata stays out of the image, but
        # each item its code reads was proved equal to retail's bytes, so those ranges count as matched
        proved_path = os.path.join('build', 'image', 'proved_rodata.json')
        if os.path.isfile(proved_path):
            with open(proved_path) as handle:
                for address, length in json.load(handle):
                    found.append((address, image_bytes[address - 0x100000:address - 0x100000 + length]))
    return sorted(found)

def image_slice(address, size):
    """The linked bytes of an owned range."""
    with open(os.path.join('build', 'image', 'image.bin'), 'rb') as handle:
        handle.seek(address - 0x100000)
        return handle.read(size)

def data_symbols(address, size, owned):
    """[(start, size, is_owned)] pieces of a section: each owned range, and the gaps between them."""
    pieces, cursor = [], address
    for start, blob in owned:
        if start < cursor:  # two proved items share bytes (a string that is another's tail): the bytes already counted are cut off
            start, blob = cursor, blob[cursor - start:]
        if not blob or start + len(blob) > address + size:
            continue
        if start > cursor:
            pieces.append((cursor, start - cursor, False))
        pieces.append((start, len(blob), True))
        cursor = start + len(blob)
    if cursor < address + size:
        pieces.append((cursor, address + size - cursor, False))
    return pieces

def read_padding(path=os.path.join('config', 'us', 'padding.tsv')):
    """{(address, size)} of the zero bytes the assembler and linker leave between data objects: no C defines them, and they count as matched
    (ruled 2026-12-25; sly1-decomp counts such padding too). A row must still be a whole gap of zeros in retail."""
    if not os.path.isfile(path):
        return set()
    with open(path, encoding='utf-8') as handle:
        return {(int(columns[0], 16), int(columns[1])) for columns in (line.split('\t') for line in handle.read().split('\n')[1:]) if len(columns) >= 2}

def build_data_units():
    elf_path = os.path.join('work', 'elf', 'SCUS_973.16')
    if not os.path.isfile(elf_path):
        return
    with open(elf_path, 'rb') as handle:
        image = ELFFile(handle)
        for name, section_name in DATA_SECTIONS:
            section = image.get_section_by_name(section_name)
            if section is None or not section['sh_size']:
                continue
            if original_data.covers_section(ORIGINAL_DATA, section['sh_addr'], section['sh_size']):
                continue  # original data (the IOP modules, the VU microprograms): left out of the totals, config/us/original_data.tsv
            blob_directory = os.path.join('build', 'objdiff', 'data', name)
            os.makedirs(blob_directory, exist_ok=True)
            retail, address = section.data(), section['sh_addr']
            owned = owned_rodata(name) if name in ('rodata', 'data') else []
            padding = read_padding()
            header_line = f'.section {section_name}, "a", @progbits\n'
            # objdiff counts a data section as matched only when all of it matches, so the C-owned ranges are a unit of their own
            groups = {'': ([header_line], [header_line]), '-c': ([header_line], [header_line])}
            inside = [row for row in ORIGINAL_DATA if address <= row['address'] < address + section['sh_size']]
            for start, size, is_owned in original_data.without_ranges(data_symbols(address, section['sh_size'], owned), inside):
                symbol = f'D_{start:08X}'
                if not is_owned and (start, size) in padding and not any(retail[start - address:start - address + size]):
                    is_owned = True  # zero padding, counted as matched (config/us/padding.tsv); the linked image holds the same zeros
                blob = os.path.join(blob_directory, symbol + '.bin')
                open(blob, 'wb').write(retail[start - address:start - address + size])
                target_lines, base_lines = groups['-c' if is_owned else '']
                target_lines.append(f'.globl {symbol}\n.type {symbol}, @object\n{symbol}:\n.incbin "{blob}"\n.size {symbol}, {size}\n')
                if is_owned:
                    compiled_blob = os.path.join(blob_directory, symbol + '.compiled.bin')
                    open(compiled_blob, 'wb').write(image_slice(start, size))
                    base_lines.append(f'.globl {symbol}\n.type {symbol}, @object\n{symbol}:\n.incbin "{compiled_blob}"\n.size {symbol}, {size}\n')
            for suffix, (target_lines, base_lines) in groups.items():
                if len(target_lines) == 1:
                    continue
                unit = 'data/' + name + suffix
                expected, base = os.path.join(EXPECTED, unit + '.o'), os.path.join(BASE, unit + '.o')
                os.makedirs(os.path.dirname(expected), exist_ok=True)
                os.makedirs(os.path.dirname(base), exist_ok=True)
                source, base_source = expected[:-2] + '.s', base[:-2] + '.s'
                open(source, 'w').write(''.join(target_lines))
                open(base_source, 'w').write(''.join(base_lines))
                run([BINUTILS + '-as', '-EL', '-march=r5900', '-mabi=eabi', '-G0', '-o', expected, source])
                run([BINUTILS + '-as', '-EL', '-march=r5900', '-mabi=eabi', '-G0', '-o', base, base_source])
                data_units.append({'name': unit, 'target_path': expected, 'base_path': base, 'metadata': {'progress_categories': ['data'], 'complete': suffix == '-c'}})

build_data_units()
os.makedirs(os.path.join('progress', 'us'), exist_ok=True)
with open(os.path.join('progress', 'us', 'original_data.json'), 'w') as handle:
    json.dump(original_data.summary(ORIGINAL_DATA), handle, indent=1)
    handle.write('\n')

configuration = {
    '$schema': 'https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json',
    'custom_make': 'true', 'custom_args': [], 'build_target': False, 'build_base': False, 'watch_patterns': [],
    'units': [{'name': unit, 'target_path': os.path.join(EXPECTED, unit + '.o'), 'base_path': os.path.join(BASE, unit + '.o'),
               'metadata': {'progress_categories': categories_of(unit), 'complete': all(function['address'] in manifest for function in units[unit])}} for unit in sorted(units)] + data_units,
    'progress_categories': [{'id': category['id'], 'name': category['name']} for category in CATEGORY_CONFIG['categories']],
}
with open('objdiff.json', 'w') as handle:
    json.dump(configuration, handle, indent=2)
print(f'objdiff.json: {len(units)} units, {len(data_units)} data units')
os.makedirs(os.path.join('progress', 'us'), exist_ok=True)
subprocess.run([OBJDIFF, 'report', 'generate', '-p', '.', '-o', os.path.join('progress', 'us', 'report.json')], check=True)
subprocess.run([sys.executable, os.path.join('scripts', 'blockers_report.py'), os.path.join('progress', 'us', 'report.json')], check=True)  # permanent blockers count as finished, as in sly1-decomp (docs/build/vu0-mmi.md)
report = json.load(open(os.path.join('progress', 'us', 'report.json')))
measures = report['measures']
print({key: measures[key] for key in ('fuzzy_match_percent', 'total_code', 'matched_code', 'matched_code_percent', 'total_functions', 'matched_functions', 'total_data', 'matched_data', 'matched_data_percent') if key in measures})
