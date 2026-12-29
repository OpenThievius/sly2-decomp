#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""make_whole_files.py: writes whole-file sources (config/us/whole_files.tsv, ) from the file boundaries of the
constructor list and the per-function sources of src/, and proves each one against retail before it is listed.

A whole file holds the functions of one retail file in address order: a matched function's source (src/MANIFEST.tsv) and
`INCLUDE_ASM(0xADDRESS);` at file scope for each function that is not matched yet. The per-function sources are merged: their includes go to
the top once; a top-level item (type, declaration, helper) that two sources write the same way is kept once; a type or a helper that two
sources define differently keeps its name in the first and takes the function's address as a suffix in the later ones; a declaration of a
function the file defines is dropped when it disagrees with the definition. M2C_UNK becomes s32 (what include/m2c_macros.h defines it as),
tabs become four spaces. A file whose matched sources are all C stays C; otherwise it is C++ and its C sources go inside `extern "C" { }`,
the linkage their per-function objects had. The constructor wrapper and the static initializer stay as they are.

  .venv/bin/python scripts/build/make_whole_files.py --boundaries work/boundaries/file_boundaries.tsv --list
  .venv/bin/python scripts/build/make_whole_files.py --boundaries ... --prove [--write] [--limit N] [--report work/boundaries/stage4_report.tsv]

--prove compiles every candidate (scripts/build/compile_unit.py, INCLUDE_ASM expanded from build/splat) in a scratch directory and compares
the object's .text with retail's bytes of the range, relocated fields masked on both sides (scripts/matching/compare.py's masks); a file is
proved when the sizes are equal, every word is equal and the object uses no data of its own (what scripts/build/link_image.py needs to link it
whole). --write writes the proved files to src/ and prints their config/us/whole_files.tsv rows (it never edits that list).

A whole file is the only record of the functions in its range (scripts/matching/export_src.py publishes no per-function copy of them).

  .venv/bin/python scripts/build/make_whole_files.py --land 0xADDRESS [--source PATH] [--dry-run --output PATH]

--land puts a function that scores 0 on its own (its per-function source, by default the registry's) into its whole file in place of its
INCLUDE_ASM line, merged as above, and writes the file only when the whole range proves again; scripts/matching/record.py does it for every
new match inside a whole file. cut_function() gives one function of a whole object (objdiff), function_symbols() their offsets (PAL)."""
import argparse
import concurrent.futures
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'scripts', 'matching'))
sys.path.insert(0, os.path.join(ROOT, 'scripts'))
import tables  # noqa: E402
# the C/C++ text of a source as top-level items (split, classify, rename, merge, cut and insert): source_items.py; imported here
# under the same names, which the other tools and the tests reach as make_whole_files.<name>
from source_items import (  # noqa: E402,F401
    skip_literal, code_only, split_items, classify, function_name, normalized,
    rename, leading_comments_length, flatten_extern_c, clean_text, is_struct_definition, to_c,
    declared_name, Merge, item_spans, remove_item_at, tidy, include_asm_marker,
    whole_file_of, insert_function, MANGLED,
)

ELF = os.path.join(ROOT, 'work', 'elf', 'SCUS_973.16')
SCRATCH = os.path.join(ROOT, 'work', 'boundaries', 'whole_build')
HEADER = '// SPDX-License-Identifier: GPL-3.0-or-later\n'
CLEANUP_LEFT = re.compile(r'M2C_FIELD\b|/\* Error|\b(?:unk_[0-9A-Fa-f]+|phi_[a-z0-9_]+|saved_reg_\w+)\b')
GENERIC_NAME = re.compile(r'^(?:func|fun|sub|FUN)_[0-9A-Fa-f]+$|[0-9A-Fa-f]{6,}')


# ---------------------------------------------------------------- reading the inputs

def read_table(path):
    """The rows of a tab-separated file with a header line, as dicts."""
    lines = [line.rstrip('\n') for line in open(path) if line.strip()]
    names = lines[0].split('\t')
    return [dict(zip(names, line.split('\t'))) for line in lines[1:]]


def manifest(path=None):
    """{address: (name, size, source relative to src/)} of src/MANIFEST.tsv."""
    rows = read_table(path or os.path.join(ROOT, 'src', 'MANIFEST.tsv'))
    return {int(row['address'], 16): (row['name'], int(row['size']), row['file']) for row in rows}


def listed_addresses(name):
    """Addresses of config/us/<name> (one per line, `#` comments)."""
    path = os.path.join(ROOT, 'config', 'us', name)
    if not os.path.exists(path):
        return set()
    return {int(line.split()[0], 16) for line in open(path) if line.strip() and not line.startswith('#')}


def evidenced_rows(boundaries_path):
    """The boundary rows whose end is the constructor list and whose confidence is high or medium, as (start, end, row)."""
    rows = []
    for row in read_table(boundaries_path):
        if row['confidence'] in ('high', 'medium') and row['end_evidence'].startswith('ctor_list'):
            rows.append((int(row['start'], 16), int(row['end'], 16), row))
    return rows


def object_data_use(object_path):
    """'rodata' when the object's .text reads its own .rodata, 'data' when it relocates against another section of its own, else None."""
    from elftools.elf.elffile import ELFFile
    with open(object_path, 'rb') as handle:
        elf = ELFFile(handle)
        relocations = elf.get_section_by_name('.rel.text')
        symbols = elf.get_section_by_name('.symtab')
        use = None
        for relocation in (relocations.iter_relocations() if relocations else []):
            symbol = symbols.get_symbol(relocation['r_info_sym'])
            if isinstance(symbol['st_shndx'], int):
                section = elf.get_section(symbol['st_shndx']).name
                if section == '.rodata':
                    use = use or 'rodata'
                elif section != '.text':
                    use = 'data'
        return use


def exclusion(functions, matched, swapped):
    """Why a file cannot take the whole-file path as it is (None when it can): a matched function with its own data other than .rodata
    (the link sends it back to the per-function path), one in a per-function flag list, or one that does not link from C today."""
    flagged = listed_addresses('move_movables.txt') | listed_addresses('vu0_regs.txt') | listed_addresses('sony_gcc29.txt') | listed_addresses('sony_gcc29_01.txt')
    for address in functions:
        if address not in matched:
            continue
        if address in flagged:
            return f'per-function flag list ({address:#X})'
        object_path = os.path.join(ROOT, 'build', 'units', matched[address][2] + '.o')
        if not os.path.isfile(object_path):
            return f'no per-function object ({address:#X})'
        use = object_data_use(object_path)
        if use == 'data':  # own .rodata links (link_image.py), proves (compare_object) and cuts (cut_function); other data does not yet
            return f'own {use} ({address:#X})'
        if address not in swapped:
            return f'not linked from C today ({address:#X})'
    return None


# ---------------------------------------------------------------- building one whole file

def whole_file_name(start, functions, matched, module_hint):
    """src/-relative path of the whole file: the module directory of its first matched function and that function's name (unmangled) with
    `_file`, or `<module>_<start>` when the name is generic."""
    first = next((address for address in functions if address in matched), None)
    if first is None:
        module = module_hint
        return f'{module}/{module}_{start:x}'
    name, _, source = matched[first]
    module = os.path.dirname(source)
    plain = name.split('__')[0] if '__' in name[1:] else name
    if not plain or GENERIC_NAME.search(plain) or not re.fullmatch(r'\w+', plain):
        return f'{module}/{os.path.basename(module).replace("-", "_")}_{start:x}'
    return f'{module}/{plain}_file'


HEADER_DEFINED = '<defined by a shared header>'


def header_types(names, directory=None):
    """The struct, class and union names that the shared headers `names` (and the headers of include/ they include in turn) define with a
    body: a per-function source that defines one of them locally takes the address suffix in a whole file holding that header, since one
    unit cannot hold both definitions."""
    directory = directory or os.path.join(ROOT, 'include')
    found, pending, seen = set(), list(names), set()
    while pending:
        name = pending.pop()
        path = os.path.join(directory, name)
        if name in seen or not os.path.isfile(path):
            continue
        seen.add(name)
        text = code_only(open(path).read())
        pending += re.findall(r'^\s*#\s*include\s*"([^"]+)"', text, flags=re.M)
        found.update(re.findall(r'\b(?:struct|class|union)\s+(\w+)\s*(?::[^{;]*)?\{', text))
    return found


def build_whole_file(start, end, functions, matched, read_source=None, language=None, wrap_c=True, rename_declarations=False):
    """(language, text, notes) of the whole file over [start, end): `functions` are the retail function starts in the range (build/splat),
    `matched` src/MANIFEST.tsv. `read_source(path)` returns a per-function source's text (default: from src/). The language is C when every
    matched source is C, else C++ (`language` forces one); in C++ the C sources go inside `extern "C" { }` unless `wrap_c` is false. notes
    lists the renames for the report. With `rename_declarations`, a declaration that disagrees with an earlier declaration or with a
    definition of another source is renamed in its source (address suffix) instead of being left to resolve(): every source then keeps the
    prototypes its per-function build saw, and the link finds the callee by its call site (scripts/build/link_image.py derive_addresses)."""
    read_source = read_source or (lambda path: open(os.path.join(ROOT, 'src', path)).read())
    sources = [(address, matched[address][2]) for address in functions if address in matched]
    if language is None:
        language = 'c' if sources and all(path.endswith('.c') for _, path in sources) else 'c++'
    merge = Merge(language, wrap_c, rename_declarations)
    includes_used = set()
    for address, path in sources:
        includes_used.update(re.findall(r'^\s*#\s*include\s*"([^"]+)"', read_source(path), flags=re.M))
    for name in header_types(includes_used):
        merge.defined.setdefault(name, HEADER_DEFINED)
    body = []
    if rename_declarations:
        for address in functions:
            if address in matched:
                merge.declare_definitions(clean_text(read_source(matched[address][2])), address, matched[address][2].endswith('.c'))
    for address in functions:
        if address not in matched:
            body.append(f'INCLUDE_ASM({address:#X});\n')
            continue
        body.append(merge.absorb(address, read_source(matched[address][2]), matched[address][2].endswith('.c')))
    lines = [HEADER, f'// Retail {start:#X}-{end:#X}: one source file, its end from the constructor list (config/us/whole_files.tsv).\n',
             '// Generated by scripts/build/make_whole_files.py from the per-function sources of src/MANIFEST.tsv; the rest come from assembly.\n']
    includes = merge.includes
    if any(line.startswith('INCLUDE_ASM') for line in body):
        includes = includes + ['#include "include_asm.h"']
    lines += [include + '\n' for include in includes]
    text = ''.join(lines) + '\n' + '\n'.join(body)
    return language, text, merge.notes


CONFLICT = re.compile(r'conflicting types for|new declaration|declaration of C function .* conflicts with|redefinition of|ambiguates old declaration|'
                      r'previous declaration of .* with C\+\+ linkage|redeclaration of|conflicts with previous declaration|'
                      r'conflicting declaration|declared with C\+\+ linkage|declared .* with C linkage')
ERROR_LINE = re.compile(r'^(.*?):(\d+): (.*)$')


def resolve(text, language, compile_source, limit=60):
    """(text, notes, error): the whole file after removing, one compile at a time, every later declaration or type that conflicts with an
    earlier one (the first declaration of a name wins, as one header would give it). error is the first compile error left, or None."""
    notes = []
    for _ in range(limit):
        ok, message = compile_source(text, language)
        if ok:
            return text, notes, None
        errors = [ERROR_LINE.match(line) for line in message.split('\n')]
        errors = [match for match in errors if match and 'warning:' not in match.group(3)]
        own = [match for match in errors if match.group(1).endswith(('.c', '.cpp')) and not match.group(1).startswith(os.path.join(ROOT, 'include'))]
        first = errors[0] if errors else None
        if first is None or not CONFLICT.search(first.group(3)):
            return text, notes, (first.group(3) if first else message.strip().split('\n')[-1])[:300]
        removed = None
        if first in own:
            text, removed = remove_item_at(text, int(first.group(2)))
        if removed is None:
            # the conflict is reported on a definition (or on a header line): drop the earlier declaration it names instead
            earlier = [match for match in own if match is not first and int(match.group(2)) != int(first.group(2))]
            for match in earlier[:1]:
                text, removed = remove_item_at(text, int(match.group(2)))
        if removed is None:
            return text, notes, first.group(3)[:300]
        notes.append('dropped: ' + normalized(removed)[:120])
    return text, notes, 'too many conflicts'


# ---------------------------------------------------------------- proving one whole file

def retail_words(address, size):
    import compare
    return compare.read_target_words(ELF, address, size)


def rodata_cause(elf, text_data, start):
    """None when the object's own .rodata (what its code reads, trimmed as scripts/build/link_image.py trims it) is retail's bytes at the one
    base its hi/lo pairs give, relocated words (jump table entries) masked; else the cause. The base is where the file's own .rodata sits."""
    import compare
    rodata, relocations = elf.get_section_by_name('.rodata'), elf.get_section_by_name('.rel.text')
    symbols, index = elf.get_section_by_name('.symtab'), elf.get_section_index('.rodata')
    entries = [(r['r_offset'], r['r_info_type'], symbols.get_symbol(r['r_info_sym'])) for r in relocations.iter_relocations()]
    signed = lambda value: value - 0x10000 if value & 0x8000 else value
    word = lambda blob, offset: int.from_bytes(blob[offset:offset + 4], 'little')
    retail = retail_words(start, len(text_data))
    bases = set()
    for position, (offset, kind, symbol) in enumerate(entries):
        if kind != 5 or symbol['st_shndx'] != index:
            continue
        low = next((o for o, k, s in entries[position + 1:] if k == 6 and s['st_shndx'] == index), None)
        if low is None:
            return 'rodata: a hi16 without a lo16'
        retail_value = ((retail[offset // 4] & 0xFFFF) << 16) + signed(retail[low // 4] & 0xFFFF)
        object_value = ((word(text_data, offset) & 0xFFFF) << 16) + signed(word(text_data, low) & 0xFFFF)
        bases.add(retail_value - object_value)
    if len(bases) != 1:
        return retarget_cause(elf, text_data, start, entries, index, retail, signed, word)
    base = next(iter(bases))
    data = rodata.data()
    masked = {r['r_offset'] // 4 for r in (elf.get_section_by_name('.rel.rodata').iter_relocations() if elf.get_section_by_name('.rel.rodata') else [])}
    end = len(data.rstrip(b'\0'))
    end = max([end] + [4 * word_index + 4 for word_index in masked])
    end = (end + 3) & ~3
    target = retail_words(base, end)
    for word_index in range(end // 4):
        if word_index in masked:
            continue
        if word(data, word_index * 4) != target[word_index]:
            return f'rodata differs at {base + word_index * 4:#X}'
    return None


def retarget_cause(elf, text_data, start, entries, rodata_index, retail, signed, word):
    """None when every item of the object's .rodata that its code reads is retail's bytes at the address its hi/lo pair gives: the check
    scripts/build/link_image.py retarget_rodata makes for a file whose rodata has no single base (retail keeps the rodata of assembly
    functions between its own); a string by its text, any other item (a float, a jump table: its relocated words resolved to the file's
    address plus the addend) over its own length up to the next item the code reads. Else the cause."""
    rodata = elf.get_section_by_name('.rodata')
    relocated = elf.get_section_by_name('.rel.rodata')
    text_index = elf.get_section_index('.text')
    symbols = elf.get_section_by_name('.symtab')
    # the section as trim_rodata cuts it: at its last non-zero byte (a relocated word counts)
    data = rodata.data()
    table = [(r['r_offset'], r['r_info_type'], symbols.get_symbol(r['r_info_sym'])['st_shndx']) for r in relocated.iter_relocations()] if relocated else []
    end = len(data.rstrip(b'\0'))
    end = max([end] + [offset + 4 for offset, _, _ in table])
    data = data[:end]
    resolved = bytearray(data)
    for offset, kind, section in table:
        if kind != 2 or section != text_index or offset + 4 > len(data):
            return f'rodata: the relocation at rodata+{offset:#x} is not a word that points into this file (type {kind})'
        resolved[offset:offset + 4] = ((word(data, offset) + start) & 0xFFFFFFFF).to_bytes(4, 'little')
    resolved = bytes(resolved)
    printable = lambda blob: len(blob) >= 2 and all(32 <= byte < 127 or byte in (9, 10, 13) for byte in blob)
    own_string = lambda at: data[at:data.find(0, at)] if data.find(0, at) >= 0 else data[at:]
    table_words = {offset for offset, _, _ in table}  # a relocated word is a jump table entry, never text (its low bytes can look like it)
    is_text = lambda at: at not in table_words and printable(own_string(at))
    references = {}
    for position, (offset, kind, symbol) in enumerate(entries):
        if kind != 5 or symbol['st_shndx'] != rodata_index:
            continue
        low = next((o for o, k, s in entries[position + 1:] if k == 6 and s['st_shndx'] == rodata_index), None)
        if low is None:
            return 'rodata: a hi16 without a lo16'
        retail_value = ((retail[offset // 4] & 0xFFFF) << 16) + signed(retail[low // 4] & 0xFFFF)
        object_value = ((word(text_data, offset) & 0xFFFF) << 16) + signed(word(text_data, low) & 0xFFFF)
        if not 0 <= object_value < len(data):
            return f'rodata: the load at text+{offset:#x} reaches rodata+{object_value:#x}, outside the object\'s {len(data):#x} bytes'
        if references.setdefault(object_value, retail_value) != retail_value:
            return f'rodata: rodata+{object_value:#x} is loaded from both {references[object_value]:#x} and {retail_value:#x}'
    object_starts, retail_starts = sorted(references), sorted(references.values())
    for object_value, retail_value in references.items():
        retail_blob = retail_words(retail_value, 4 * ((len(data) + 3) // 4))
        retail_bytes = b''.join(item.to_bytes(4, 'little') for item in retail_blob)
        if is_text(object_value):
            text_here = own_string(object_value)
            if retail_bytes[:len(text_here)] != text_here or retail_bytes[len(text_here):len(text_here) + 1] not in (b'\0',):
                return f'rodata: the literal at rodata+{object_value:#x} is not the string retail has at {retail_value:#X}'
            continue
        object_end = next((value for value in object_starts if value > object_value), len(resolved))
        retail_end = next((value for value in retail_starts if value > retail_value), None)
        length = min(object_end - object_value, retail_end - retail_value) if retail_end is not None else object_end - object_value
        if object_value in table_words:  # a jump table is its relocated words: the alignment padding after it is not its own
            entries = 0
            while object_value + 4 * entries in table_words:
                entries += 1
            length = min(length, 4 * entries)
        if length < 4 or resolved[object_value:object_value + length] != retail_bytes[:length]:
            return f'rodata differs at {retail_value:#X} (rodata+{object_value:#x}, {length:#x} bytes)'
    return None


def compare_object(object_path, start, end):
    """None when the object's .text is retail's [start, end) with relocated fields masked and its own .rodata (if it reads any) is retail's
    bytes where its code points, else the cause. Data other than .rodata is not handled yet."""
    import compare
    from elftools.elf.elffile import ELFFile
    with open(object_path, 'rb') as handle:
        elf = ELFFile(handle)
        text = elf.get_section_by_name('.text')
        data = text.data()
        masks = {}
        relocations = elf.get_section_by_name('.rel.text')
        symbols = elf.get_section_by_name('.symtab')
        uses_rodata = False
        for relocation in (relocations.iter_relocations() if relocations else []):
            symbol = symbols.get_symbol(relocation['r_info_sym'])
            if isinstance(symbol['st_shndx'], int):
                section = elf.get_section(symbol['st_shndx']).name
                if section == '.rodata':
                    uses_rodata = True
                elif section == '.bss':  # an object the file defines: the relocated fields are masked here, link_image.py link_whole_data and
                    pass                 # `make elf` prove the addresses (InitEmitb_file.cpp)
                elif section != '.text':
                    return f'relocation into its own {section}'
            masks[relocation['r_offset'] // 4] = compare.MASK_BY_RELOCATION_TYPE.get(relocation['r_info_type'], 0xFFFFFFFF)
        if len(data) != end - start:
            return f'size {len(data):#x}, retail {end - start:#x}'
        target = retail_words(start, end - start)
        for index in range(len(data) // 4):
            word = int.from_bytes(data[index * 4:index * 4 + 4], 'little')
            mask = masks.get(index, 0xFFFFFFFF)
            if word & mask != target[index] & mask:
                return f'bytes differ at {start + index * 4:#X}'
        return rodata_cause(elf, data, start) if uses_rodata else None


def compiler(name, vu0=False, movables=False, flags=()):
    """A compile_source(text, language) -> (ok, message) for resolve(), compiling in the scratch directory under `name`; `vu0` adds the
    VU0 register flag, the flag set of a whole file whose start is listed in config/us/vu0_regs.txt, and `movables` adds -fmove-all-movables,
    the flag set of a whole file whose start is listed in config/us/move_movables.txt, and `flags` are the options of its start's row in
    config/us/function_flags.tsv (configure.py builds all three so)."""
    import compile_unit
    os.makedirs(SCRATCH, exist_ok=True)

    def compile_source(text, language):
        source = os.path.join(SCRATCH, name + ('.c' if language == 'c' else '.cpp'))
        with open(source, 'w') as handle:
            handle.write(text)
        return compile_unit.compile_object(language, source, os.path.join(SCRATCH, name + '.o'), vu0=vu0, movables=movables, flags=flags)
    return compile_source


def make_and_prove(start, end, relative, functions, matched):
    """(file with extension, text, notes, cause or None): the whole file, resolved and compared with retail. A mixed file that does not
    compile as C++ is tried as C."""
    import compile_unit
    name = relative.replace('/', '__')
    compile_source = compiler(name, compile_unit.vu0_for(start), compile_unit.movables_for(start), compile_unit.flags_for(start))
    first_language, _, _ = build_whole_file(start, end, functions, matched)
    # the ways tried, in order: C++ with the C sources under extern "C" (their per-function linkage), C++ without it, then C
    attempts = [(first_language, True, False)] + ([('c++', False, False), ('c', True, False)] if first_language == 'c++' else []) + \
        [(first_language, True, True)] + ([('c++', False, True)] if first_language == 'c++' else [])
    cause = None
    for language, wrap_c, rename_declarations in attempts:
        _, text, notes = build_whole_file(start, end, functions, matched, language=language, wrap_c=wrap_c, rename_declarations=rename_declarations)
        text, dropped, error = resolve(text, language, compile_source)
        text = tidy(text)
        file = relative + ('.c' if language == 'c' else '.cpp')
        # the cause reported is the furthest any way got: differing bytes before a compile error, the most permissive way's compile error
        if error:
            cause = cause if cause and not cause.startswith('compile') else f'compile ({language}): {error}'
            continue
        ok, message = compile_source(text, language)
        if not ok:
            cause = cause if cause and not cause.startswith('compile') else f'compile ({language}): {message.strip()[:200]}'
            continue
        difference = compare_object(os.path.join(SCRATCH, name + '.o'), start, end)
        if difference:
            cause = difference
            continue
        way = f'{language}{"" if language == "c" or wrap_c else ", C sources without extern C"}{", declarations renamed" if rename_declarations else ""}'
        return file, text, [way] + notes + dropped, None
    return relative + ('.c' if first_language == 'c' else '.cpp'), text, notes, cause


# ---------------------------------------------------------------- one function of a whole object

COMPILER_MARKERS = ('gcc2_compiled.', '__gnu_compiled_c', '__gnu_compiled_cplusplus')


def function_symbols(object_path):
    """{offset in .text: symbol name} of the functions a whole object defines (its C functions and its INCLUDE_ASM labels: the named .text
    symbols other than the compiler's markers). A function's retail address is the whole file's start plus its offset."""
    from elftools.elf.elffile import ELFFile
    with open(object_path, 'rb') as handle:
        elf = ELFFile(handle)
        text_index = elf.get_section_index('.text')
        found = {}
        for symbol in elf.get_section_by_name('.symtab').iter_symbols():
            if symbol['st_shndx'] == text_index and symbol.name and symbol['st_info']['type'] in ('STT_FUNC', 'STT_NOTYPE') and \
                    not symbol.name.startswith(COMPILER_MARKERS + ('.',)):
                found.setdefault(symbol['st_value'], symbol.name)
        return found


def write_object(output, code, symbols, local_count, relocations, flags=0, alignment=8, rodata=None):
    """Writes a little-endian MIPS relocatable object with one .text (`code`), its .rel.text and a symbol table. `symbols` are (name, value,
    size, info) after the null symbol, all defined in .text except the ones whose info has a binding (info >> 4) and no type, which are
    undefined; a fifth element, when present, is the symbol's section index (6 for .rodata). The first `local_count` entries (the null one
    included) are local. `relocations` are (offset, symbol index, type). `rodata`, when given, is (bytes, alignment, relocations): a .rodata
    section (index 6) and its .rel.rodata (index 7) after the five sections of an object without one."""
    import struct
    names = bytearray(b'\0')
    entries = [struct.pack('<IIIBBH', 0, 0, 0, 0, 0, 0)]
    for symbol in symbols:
        name, value, size, info = symbol[:4]
        position = len(names)
        names.extend(name.encode() + b'\0')
        undefined = info >> 4 and not info & 0xF
        section = symbol[4] if len(symbol) > 4 else 1
        entries.append(struct.pack('<IIIBBH', position if name else 0, value, size, info, 0, 0 if undefined else section))
    pack_relocations = lambda items: b''.join(struct.pack('<II', place, index << 8 | kind) for place, index, kind in items)
    relocation_bytes = pack_relocations(relocations)
    section_names = b'\0.text\0.rel.text\0.symtab\0.strtab\0.shstrtab\0' + (b'.rodata\0.rel.rodata\0' if rodata else b'')
    blobs = [bytes(code), relocation_bytes, b''.join(entries), bytes(names), section_names]
    if rodata:
        blobs += [bytes(rodata[0]), pack_relocations(rodata[2])]
    positions, cursor = [], 52
    for blob in blobs:
        cursor = (cursor + 15) & ~15
        positions.append(cursor)
        cursor += len(blob)
    section_count = 8 if rodata else 6
    section_table = (cursor + 3) & ~3
    out = bytearray(section_table + 40 * section_count)
    out[:52] = struct.pack('<4sBBBB8sHHIIIIIHHHHHH', b'\x7fELF', 1, 1, 1, 0, bytes(8), 1, 8, 1, 0, 0, section_table, flags, 52, 0, 0, 40, section_count, 5)
    for blob, position in zip(blobs, positions):
        out[position:position + len(blob)] = blob
    headers = [bytes(40),
               struct.pack('<10I', 1, 1, 6, 0, positions[0], len(code), 0, 0, alignment, 0),
               struct.pack('<10I', 7, 9, 0, 0, positions[1], len(relocation_bytes), 3, 1, 4, 8),
               struct.pack('<10I', 17, 2, 0, 0, positions[2], len(blobs[2]), 4, local_count, 4, 16),
               struct.pack('<10I', 25, 3, 0, 0, positions[3], len(names), 0, 0, 1, 0),
               struct.pack('<10I', 33, 3, 0, 0, positions[4], len(section_names), 0, 0, 1, 0)]
    if rodata:
        headers += [struct.pack('<10I', 43, 1, 2, 0, positions[5], len(blobs[5]), 0, 0, rodata[1], 0),
                    struct.pack('<10I', 51, 9, 0, 0, positions[6], len(blobs[6]), 3, 6, 4, 8)]
    out[section_table:] = b''.join(headers)
    os.makedirs(os.path.dirname(output) or '.', exist_ok=True)
    with open(output, 'wb') as handle:
        handle.write(out)


def cut_function(object_path, offset, output):
    """(output, outside): a relocatable object holding only the function of the whole object that starts at `offset` (up to the next
    function, function_symbols()), with its relocations. Every other function it refers to becomes an undefined global name, so a call to
    it reads as a call by name; `outside` maps those names to their offsets in the whole object (retail address = start + offset). When the
    function reads the object's own .rodata, the cut carries that whole section, as a per-function object carries its own: the code's
    offsets into it stay as they are, and a jump table entry that points into the function points into the cut (one pointing elsewhere is
    left as a plain word). Raises ValueError when no function starts at `offset` or a relocation points into the object other than at a
    named .text symbol or its .rodata."""
    import struct
    from elftools.elf.elffile import ELFFile
    functions = function_symbols(object_path)
    if offset not in functions:
        raise ValueError(f'no function at offset {offset:#x}')
    with open(object_path, 'rb') as handle:
        elf = ELFFile(handle)
        text = elf.get_section_by_name('.text')
        text_index = elf.get_section_index('.text')
        rodata_section = elf.get_section_by_name('.rodata')
        rodata_index = elf.get_section_index('.rodata') if rodata_section is not None else None
        end = next((value for value in sorted(functions) if value > offset), text['sh_size'])
        code = text.data()[offset:end]
        symbol_table = elf.get_section_by_name('.symtab')
        symbols = list(symbol_table.iter_symbols())
        relocation_section = elf.get_section_by_name('.rel.text')
        relocations = [(relocation['r_offset'], relocation['r_info_type'], relocation['r_info_sym'])
                       for relocation in (relocation_section.iter_relocations() if relocation_section else [])
                       if offset <= relocation['r_offset'] < end]
        rodata_relocation_section = elf.get_section_by_name('.rel.rodata')
        rodata_relocations = [(relocation['r_offset'], relocation['r_info_type'], relocation['r_info_sym'])
                              for relocation in (rodata_relocation_section.iter_relocations() if rodata_relocation_section else [])]
        rodata_bytes = bytearray(rodata_section.data()) if rodata_section is not None else None
        rodata_alignment = rodata_section['sh_addralign'] if rodata_section is not None else 0
        flags, alignment = elf['e_flags'], text['sh_addralign']
    uses_rodata = rodata_index is not None and any(symbols[number]['st_shndx'] == rodata_index for _, _, number in relocations)
    table, index_of, outside = [('', 0, 0, 3)], {}, {}  # after the null symbol: the .text section's
    if uses_rodata:
        table.append(('', 0, 0, 3, 6))  # the .rodata section's
    for number, symbol in enumerate(symbols):
        if symbol['st_shndx'] == text_index and symbol.name and offset <= symbol['st_value'] < end:
            index_of[number] = len(table) + 1
            kind = {'STT_FUNC': 2, 'STT_OBJECT': 1}.get(symbol['st_info']['type'], 0)
            table.append((symbol.name, symbol['st_value'] - offset, symbol['st_size'], kind))
        elif uses_rodata and symbol['st_shndx'] == rodata_index:
            if symbol['st_info']['type'] == 'STT_SECTION':
                index_of[number] = 2
            else:
                index_of[number] = len(table) + 1
                table.append((symbol.name, symbol['st_value'], symbol['st_size'], {'STT_OBJECT': 1}.get(symbol['st_info']['type'], 0), 6))
    local_count = len(table) + 1
    for place, kind, number in relocations:
        if number in index_of:
            continue
        symbol = symbols[number]
        if symbol['st_shndx'] == text_index and symbol.name and symbol['st_info']['type'] != 'STT_SECTION':
            outside[symbol.name] = symbol['st_value']
        elif (symbol['st_shndx'] != 'SHN_UNDEF' or not symbol.name) and tables.global_address(symbol.name) is None:
            # an object the file defines under a name that gives its address (link_image.py link_whole_data) is cut as a name too
            raise ValueError(f'relocation at {place:#x} against {symbol.name or "a section"}: not a name')
        index_of[number] = len(table) + 1
        table.append((symbol.name, 0, 0, 0x10))  # an undefined global name
    rodata = None
    if uses_rodata:
        kept = []
        for place, kind, number in rodata_relocations:
            symbol = symbols[number]
            if kind != 2 or symbol['st_shndx'] != text_index:  # R_MIPS_32 into .text: a jump table entry
                continue
            word, = struct.unpack_from('<I', rodata_bytes, place)
            target = word + (0 if symbol['st_info']['type'] == 'STT_SECTION' else symbol['st_value'])
            if offset <= target < end:
                struct.pack_into('<I', rodata_bytes, place, target - offset)
                kept.append((place, 1, kind))
        rodata = (rodata_bytes, rodata_alignment, kept)
    write_object(output, code, table, local_count, [(place - offset, index_of[number], kind) for place, kind, number in relocations], flags,
                 alignment, rodata)
    return output, outside


# ---------------------------------------------------------------- landing one function in a whole file


def registry_source(address):
    """The source data/matching/functions.tsv records for `address` (the per-function source a worker matched), or None."""
    for row in read_table(os.path.join(ROOT, 'data', 'matching', 'functions.tsv')):
        if int(row['address'], 16) == address:
            return os.path.join(ROOT, row['source']) if row.get('source') else None
    return None


def already_landed(address, name, wholes=None, text=None):
    """True when `address`'s whole file has no INCLUDE_ASM line for it left and defines a function called `name`: it was landed there
    already (by hand, or by an earlier make_whole_files.py --land), so the whole file is its record and `make elf` its proof."""
    found = whole_file_of(address, wholes)
    if found is None:
        return False
    if text is None:
        path = os.path.join(ROOT, 'src', found[2])
        if not os.path.isfile(path):
            return False
        text = open(path).read()
    if include_asm_marker(address).search(text):
        return False
    return re.search(r'\b%s\s*\([^;{}]*\)\s*(?:const\s*)?\{' % re.escape(name), code_only(text)) is not None


def promote_to_cpp(file, wholes_path=None):
    """Renames the C whole file src/<file> to .cpp and its config/us/whole_files.tsv row with it: a whole file is built as one language, so a
    C file takes a C++ function by becoming C++ (land() does this only once the C++ text proves). Returns the new relative path."""
    new_file = file[:-2] + '.cpp'
    os.replace(os.path.join(ROOT, 'src', file), os.path.join(ROOT, 'src', new_file))
    wholes_path = wholes_path or os.path.join(ROOT, 'config', 'us', 'whole_files.tsv')
    text = open(wholes_path).read()
    text = re.sub(r'(\t)%s$' % re.escape(file), lambda match: match.group(1) + new_file, text, count=1, flags=re.M)
    with open(wholes_path, 'w') as handle:
        handle.write(text)
    return new_file


def land(address, source_path, wholes=None, compile_source=None, prove=None, write=True):
    """(ok, message, text) of landing a function that scores 0 on its own in its whole file: its INCLUDE_ASM line becomes its source
    (insert_function), the conflicts the merge leaves are resolved by compiling (resolve), and the whole range is compiled and compared with
    retail (compare_object) before anything is written. A failure leaves the file as it was and says why. With `write` false nothing is
    written (a dry run: text is what would be written). `compile_source(text, language)` and `prove()` stand in for the compiler and the
    comparison in tests."""
    found = whole_file_of(address, wholes)
    if found is None:
        return False, f'{address:#X} is in no whole file', None
    start, end, file = found
    # the compiler lists (the SDK range) are per function: a whole file has one flag set and cannot take one function's compiler
    flagged = listed_addresses('sony_gcc29.txt') | listed_addresses('sony_gcc29_01.txt')
    if address in flagged:
        return False, f'{address:#X} is in a per-function flag list; src/{file} has one flag set: not changed', None
    # the VU0 flag (a function using the VU0 helpers of include/vu0inline.h) becomes the whole file's flag when the whole file proves with
    # it: its start is then listed in config/us/vu0_regs.txt, the one flag set of that file
    vu0_list = listed_addresses('vu0_regs.txt')
    vu0 = address in vu0_list or start in vu0_list
    # -fmove-all-movables the same way: a function listed in config/us/move_movables.txt gives the whole file that flag as its one flag set
    # when the whole range proves with it (the file's start is then listed there, as configure.py builds a whole file with its start's flags)
    movables_list = listed_addresses('move_movables.txt')
    movables = address in movables_list or start in movables_list
    # config/us/function_flags.tsv the same way: the function's options become its whole file's when the whole range proves with them
    import compile_unit
    start_flags = compile_unit.function_flags().get(start, [])
    flags = start_flags or compile_unit.function_flags().get(address, [])
    path = os.path.join(ROOT, 'src', file)
    whole_text = open(path).read()
    if not include_asm_marker(address).search(whole_text):
        return False, f'src/{file} has no INCLUDE_ASM({address:#X}) line: not changed', None
    if not source_path or not os.path.isfile(source_path):
        return False, f'no source for {address:#X} ({source_path}): src/{file} not changed', None
    language = 'c' if file.endswith('.c') else 'c++'
    source_text, source_is_c = open(source_path).read(), source_path.endswith('.c')
    promote = language == 'c' and not source_is_c  # a C++ function in a C file: the file can only take it as C++
    if promote:
        language = 'c++'
    name = f'land_{address:X}'
    compile_source = compile_source or compiler(name, vu0, movables, flags)
    prove = prove or (lambda: compare_object(os.path.join(SCRATCH, name + '.o'), start, end))
    attempts = [(True, False)] + ([(False, False)] if language == 'c++' and source_is_c else []) + [(True, True)]
    cause = None
    for wrap_c, rename_declarations in attempts:
        text, notes = insert_function(whole_text, address, source_text, source_is_c, language, wrap_c, rename_declarations)
        text, dropped, error = resolve(text, language, compile_source)
        text = tidy(text)
        if error:
            cause = cause or f'compile ({language}): {error}'
            continue
        ok, message = compile_source(text, language)
        if not ok:
            cause = cause or f'compile ({language}): {message.strip()[:200]}'
            continue
        difference = prove()
        if difference:
            cause = difference
            continue
        left = sorted({match.group(0) for match in CLEANUP_LEFT.finditer(text)})
        if left:
            return False, f'src/{file} not changed: cleanup left in the source: {", ".join(left[:3])}', text
        if write:
            if promote:
                file = promote_to_cpp(file)
                path = os.path.join(ROOT, 'src', file)
                notes = notes + [f'the whole file becomes C++ (src/{file}, config/us/whole_files.tsv), as the function is C++']
            with open(path, 'w') as handle:
                handle.write(text)
            if vu0 and start not in vu0_list:
                with open(os.path.join(ROOT, 'config', 'us', 'vu0_regs.txt'), 'a') as handle:
                    handle.write(f'0x{start:X}\n')
                notes = notes + [f'the whole file now takes the VU0 flag ({start:#X} listed in config/us/vu0_regs.txt)']
            if movables and start not in movables_list:
                with open(os.path.join(ROOT, 'config', 'us', 'move_movables.txt'), 'a') as handle:
                    handle.write(f'0x{start:X}  # whole file {file}: its one flag set (proved with {address:#X})\n')
                notes = notes + [f'the whole file now takes -fmove-all-movables ({start:#X} listed in config/us/move_movables.txt)']
            if flags and not start_flags:
                with open(os.path.join(ROOT, 'config', 'us', 'function_flags.tsv'), 'a') as handle:
                    handle.write(f'0x{start:X}\t{" ".join(flags)}\twhole file {file}: its one flag set (proved with {address:#X})\n')
                notes = notes + [f'the whole file now takes {" ".join(flags)} ({start:#X} listed in config/us/function_flags.tsv)']
        notes = notes + dropped + ([] if write or not promote else [f'the whole file would become C++ ({file[:-2]}.cpp)'])
        return True, f'src/{file}: {address:#X} {"would land" if not write else "landed"}, {start:#X}-{end:#X} proved' + \
            (f' ({"; ".join(notes)})' if notes else ''), text
    return False, f'src/{file} not changed: {cause}', None


# ---------------------------------------------------------------- the command line

def candidates(boundaries_path):
    """[(start, end, relative path or None, exclusion or None, functions)] of the evidenced rows."""
    from asm_units import read_units, whole_files
    functions = sorted(function['address'] for function in read_units(os.path.join(ROOT, 'build', 'splat'))[1])
    matched = manifest()
    swapped = {int(line.split('\t')[0], 16) for line in open(os.path.join(ROOT, 'config', 'us', 'swapped.tsv')) if line.strip()}
    existing = {start: file for start, _, file in whole_files()}
    per_function = {source.lower() for _, _, source in matched.values()}  # a whole file never takes a per-function source's name
    result, used = [], set()
    for start, end, row in evidenced_rows(boundaries_path):
        inside = [address for address in functions if start <= address < end]
        if start in existing:
            result.append((start, end, existing[start], 'already a whole file', inside))
            continue
        reason = exclusion(inside, matched, swapped)
        hint = row['modules'].split(',')[0].replace('+', '-')
        relative = whole_file_name(start, inside, matched, hint)
        while relative.lower() in used or any(relative.lower() + extension in per_function for extension in ('.c', '.cpp')):
            relative = f'{relative}_{start:x}'
        used.add(relative.lower())
        result.append((start, end, relative, reason, inside))
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--boundaries', help='work/boundaries/file_boundaries.tsv')
    parser.add_argument('--land', metavar='ADDRESS', help='land this function (it scores 0 on its own) in its whole file: see land()')
    parser.add_argument('--source', help='--land: the per-function source (default: the registry\'s, data/matching/functions.tsv)')
    parser.add_argument('--dry-run', action='store_true', help='--land: prove but write nothing; --output gets the text')
    parser.add_argument('--output', help='--land: also write the landed whole file here')
    parser.add_argument('--list', action='store_true', help='print the candidates and why the others are left out')
    parser.add_argument('--write', action='store_true', help='write the proved files to src/ and print their whole_files.tsv rows')
    parser.add_argument('--limit', type=int, help='only the first N candidates')
    parser.add_argument('--only', help='only the candidate starting at this address')
    parser.add_argument('--jobs', type=int, default=os.cpu_count())
    parser.add_argument('--report', help='write the stage report (start, end, file, status, cause) here')
    parser.add_argument('--dump', help='write every generated text to this directory, proved or not')
    arguments = parser.parse_args()
    if arguments.land:
        address = int(arguments.land, 16)
        ok, message, text = land(address, arguments.source or registry_source(address), write=not arguments.dry_run)
        if text is not None and arguments.output:
            with open(arguments.output, 'w') as handle:
                handle.write(text)
        print(('' if ok else 'not landed: ') + message)
        return 0 if ok else 1
    if not arguments.boundaries:
        parser.error('--boundaries is needed unless --land is given')
    rows = candidates(arguments.boundaries)
    if arguments.list:
        for start, end, relative, reason, inside in rows:
            print(f'{start:#X}\t{end:#X}\t{relative}\t{reason or "candidate"}\t{len(inside)}')
        return
    matched = manifest()
    chosen = [row for row in rows if row[3] is None]
    if arguments.only:
        chosen = [row for row in chosen if row[0] == int(arguments.only, 16)]
    if arguments.limit:
        chosen = chosen[:arguments.limit]
    generated = {}  # start -> (file, text, notes, cause, end)
    with concurrent.futures.ThreadPoolExecutor(arguments.jobs) as pool:
        futures = {pool.submit(make_and_prove, start, end, relative, inside, matched): (start, end) for start, end, relative, _, inside in chosen}
        for future in concurrent.futures.as_completed(futures):
            start, end = futures[future]
            file, text, notes, cause = future.result()
            left = sorted({match.group(0) for match in CLEANUP_LEFT.finditer(text)})
            if cause is None and left:
                cause = 'cleanup left in a per-function source: ' + ', '.join(left[:3])
            generated[start] = (file, text, notes, cause, end)
    if arguments.dump:
        os.makedirs(arguments.dump, exist_ok=True)
        for file, text, _, _, _ in generated.values():
            open(os.path.join(arguments.dump, file.replace('/', '__')), 'w').write(text)
    for start in sorted(generated):
        file, _, notes, cause, end = generated[start]
        print(f'{start:#X}\t{end:#X}\t{file}\t{"converted" if cause is None else "failed"}\t{cause or ""}\t{"; ".join(notes)}')
    if arguments.report:
        with open(arguments.report, 'w') as handle:
            handle.write('start\tend\tfile\tstatus\tcause\n')
            for start, end, relative, reason, _ in rows:
                if start in generated:
                    file, _, _, cause, _ = generated[start]
                    handle.write(f'{start:#X}\t{end:#X}\t{file}\t{"converted" if cause is None else "failed"}\t{cause or ""}\n')
                else:
                    handle.write(f'{start:#X}\t{end:#X}\t{relative}\t{"existing" if reason == "already a whole file" else "out of scope"}\t{reason}\n')
    if arguments.write:
        for start in sorted(generated):
            file, text, _, cause, end = generated[start]
            if cause is not None:
                continue
            path = os.path.join(ROOT, 'src', file)
            os.makedirs(os.path.dirname(path), exist_ok=True)
            with open(path, 'w') as handle:
                handle.write(text)
            sys.stderr.write(f'{start:#X}\t{end:#X}\t{file}\n')


if __name__ == '__main__':
    sys.exit(main())
