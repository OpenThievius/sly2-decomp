#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""verify_change.py [--base HEAD] [--current REF] [--jobs N] [--prime]: does a change leave every compiled unit, US and PAL, as it was?

`make verify` and `make verify-prime`; docs/contributing/verifying.md says what it proves and what it does not.

The baseline commit is taken to be verified (`make elf`, `make pal`): a unit whose object holds the same sections and relocations
as the baseline's links to the same bytes. Exit 0 only when every unit the change can reach was proved so; a difference, a change it
cannot judge (build tooling, linker inputs, a new or removed unit) or a failed compile exits 1 and is listed.
--prime compiles every baseline unit into the cache (needed once, for the checks on renamed or vanished symbols).
--current REF verifies a commit instead of the working tree; --tree DIR a directory holding a modified copy of the tree."""
import argparse
import concurrent.futures
import hashlib
import io
import json
import os
import re
import shutil
import subprocess
import sys
import tarfile
import tempfile
import threading
import time


def find_root():
    directory = os.path.dirname(os.path.abspath(__file__))
    while not os.path.isfile(os.path.join(directory, 'configure.py')):
        directory = os.path.dirname(directory)
    return directory


ROOT = find_root()
for folder in ('scripts', 'scripts/build'):
    sys.path.insert(0, os.path.join(ROOT, folder))
import compile_unit  # noqa: E402
import elfmini  # noqa: E402
import tables  # noqa: E402
from verify_source import lexically_same, logical_lines, normalised_preprocessed, position_macros, without_comments  # noqa: E402,F401

STATE = os.environ.get('VERIFY_STATE') or os.path.join(ROOT, 'work', 'verify')  # git-ignored (/work/)
VERSION = 'verify-7'  # bump when the meaning of a cached result changes
ELF_US = os.path.join(ROOT, 'work', 'elf', 'SCUS_973.16')
DEPENDENCY_FILES = ('pyproject.toml', 'uv.lock', 'requirements.txt', 'requirements-dev.txt')  # what the build's Python runs with
TREE_PATHS = ('src', 'include', 'config', 'nonmatching', 'scripts', 'configure.py', 'data', 'Makefile', *DEPENDENCY_FILES)
# A change to one of these changes how the image is built: nothing here can prove it (run make elf / make land).
TOOLING = re.compile(r'^(configure\.py$|setup\.sh$|scripts/build/|scripts/vu/|scripts/verify_image\.py$|scripts/tables\.py$|scripts/version_check\.py$|'
                     r'scripts/matching/(compare|scorer)\.py$|config/us/(pieces\.tsv|image\.ld|sly2\.us\.yaml|checksum\.sha1)$|tools/|'
                     r'Makefile$|pyproject\.toml$|uv\.lock$|requirements[^/]*\.txt$)')
# Changed tables that decide compile options or units are read per side; these are reports or names and reach no compiler.
OPTION_TABLES = ('config/us/sony_gcc29.txt', 'config/us/sony_gcc29_01.txt', 'config/us/vu0_regs.txt', 'config/us/move_movables.txt',
                 'config/us/function_flags.tsv', 'config/us/whole_files.tsv', 'config/us/data_files.tsv', 'src/MANIFEST.tsv', 'nonmatching/MANIFEST.tsv')

times = []


def stage(name, started):
    times.append((name, time.time() - started))


def sha(*parts):
    digest = hashlib.sha1()
    for part in parts:
        data = part if isinstance(part, bytes) else str(part).encode()
        digest.update(len(data).to_bytes(8, 'little') + data)
    return digest.hexdigest()


def git(*arguments, binary=False):
    output = subprocess.check_output(['git', '-C', ROOT, *arguments])
    return output if binary else output.decode('utf-8', 'replace')


# ---------------------------------------------------------------- trees

class Tree:
    """One side of the comparison: a directory holding src/, include/, config/, nonmatching/."""

    def __init__(self, root):
        self.root = root
        self.files = {}  # relpath -> bytes or None
        self.direct = {}
        self.lock = threading.Lock()

    def read(self, path):
        if path not in self.files:
            try:
                with open(os.path.join(self.root, path), 'rb') as handle:
                    self.files[path] = handle.read()
            except OSError:
                self.files[path] = None
        return self.files[path]

    def text(self, path):
        return (self.read(path) or b'').decode('utf-8', 'replace')

    def includes(self, path):
        """(files this one names, True when an include cannot be read textually)."""
        if path not in self.direct:
            found, computed = [], False
            text = without_comments(self.text(path))
            for match in re.finditer(r'^[ \t]*#[ \t]*(?:include|include_next|import)[ \t]*(.*)$', text, re.M):
                target = re.match(r'(["<])([^">]+)[">]', match.group(1).strip())
                if not target:
                    computed = True
                    continue
                quoted, name = target.group(1) == '"', target.group(2)
                places = ([os.path.join(os.path.dirname(path), name)] if quoted else []) + [os.path.join('include', name)]
                for place in places:
                    place = os.path.normpath(place)
                    if self.read(place) is not None:
                        found.append(place)
                        break
            self.direct[path] = (found, computed)
        return self.direct[path]

    def closure(self, path):
        seen, pending, computed = [], [path], False
        have = set()
        while pending:
            current = pending.pop()
            if current in have:
                continue
            have.add(current)
            seen.append(current)
            found, odd = self.includes(current)
            computed |= odd
            pending += found
        return sorted(seen), computed


def export(commit):
    """The files of `commit` in STATE/trees/<sha>, extracted once."""
    full = git('rev-parse', '--verify', commit + '^{commit}').strip()
    directory = os.path.join(STATE, 'trees', f'{full}-{VERSION}')
    if not os.path.isfile(os.path.join(directory, '.done')):
        shutil.rmtree(directory, ignore_errors=True)
        os.makedirs(directory)
        present = [path for path in TREE_PATHS if git('ls-tree', '--name-only', full, path).strip()]
        archive = git('archive', full, *present, binary=True)
        with tarfile.open(fileobj=io.BytesIO(archive)) as handle:
            handle.extractall(directory, filter='data')
        open(os.path.join(directory, '.done'), 'w').close()
    return Tree(directory), full


def changed_files(base, current):
    if current:
        return sorted(git('diff', '--name-only', '--no-renames', '-z', base, current).split('\0')[:-1])
    changed = git('diff', '--name-only', '--no-renames', '-z', base).split('\0')[:-1]
    untracked = git('ls-files', '--others', '--exclude-standard', '-z', '--', 'src', 'include', 'config', 'nonmatching', 'scripts').split('\0')[:-1]
    return sorted(set(changed + untracked))


def tree_differences(base, current):
    found = set()
    for tree, other in ((base, current), (current, base)):
        for top in TREE_PATHS:
            folder = os.path.join(tree.root, top)
            for directory, _, names in os.walk(folder) if os.path.isdir(folder) else [(tree.root, [], [top])]:
                for name in names:
                    path = os.path.relpath(os.path.join(directory, name), tree.root)
                    if '__pycache__' not in path and not path.startswith('data/') and tree.read(path) != other.read(path):
                        found.add(path)
    return sorted(found)


# ---------------------------------------------------------------- units and their options

def listed(tree, name):
    return {int(line.split()[0], 16) for line in tree.text(f'config/us/{name}').split('\n') if line.strip() and not line.startswith('#')}


def units_of(tree):
    """{(kind, address): unit} of what configure.py compiles (and the drafts objdiff compiles)."""
    sony, sony_01 = listed(tree, 'sony_gcc29.txt'), listed(tree, 'sony_gcc29_01.txt')
    vu0, movables = listed(tree, 'vu0_regs.txt'), listed(tree, 'move_movables.txt')
    flags = {}
    for line in tree.text('config/us/function_flags.tsv').split('\n')[1:]:
        fields = line.split('\t')
        if len(fields) >= 2 and fields[0].strip():
            flags[int(fields[0], 16)] = fields[1].split()

    def unit(kind, address, path, name='', size=0):
        return {'kind': kind, 'address': address, 'path': path, 'name': name, 'size': size,
                'assembler': 'sony29-01' if address in sony_01 else 'sony29' if address in sony else None,
                'vu0': address in vu0, 'movables': address in movables, 'flags': tuple(flags.get(address, ())),
                'language': 'c' if path.endswith('.c') else 'c++'}

    units = {}
    for line in tree.text('src/MANIFEST.tsv').split('\n')[1:]:
        columns = line.split('\t')
        if len(columns) > 3 and not (len(columns) > 4 and columns[4]):
            address = int(columns[0], 16)
            units['function', address] = unit('function', address, 'src/' + columns[3], columns[1], int(columns[2]))
    for line in tree.text('config/us/whole_files.tsv').split('\n')[1:]:
        if line.strip():
            start, end, file = line.split('\t')[:3]
            units['whole', int(start, 16)] = unit('whole', int(start, 16), 'src/' + file, size=int(end, 16) - int(start, 16))
    for line in tree.text('config/us/data_files.tsv').split('\n')[1:]:
        if line.strip():
            start, end, file = line.split('\t')[:3]
            units['data', int(start, 16)] = unit('data', int(start, 16), 'src/' + file, size=int(end, 16) - int(start, 16))
    for line in tree.text('nonmatching/MANIFEST.tsv').split('\n')[1:]:
        columns = line.split('\t')
        if len(columns) > 3:
            address = int(columns[0], 16)
            units['draft', address] = unit('draft', address, 'nonmatching/' + columns[3], columns[1], int(columns[2]))
    return units


def options_of(unit):
    return tuple(unit[key] for key in ('language', 'assembler', 'vu0', 'movables', 'flags'))


# ---------------------------------------------------------------- compiling

def file_digest(path):
    try:
        with open(path, 'rb') as handle:
            return hashlib.sha1(handle.read()).hexdigest()
    except OSError:
        return 'missing'


def toolchain_digest():
    parts = [VERSION, ' '.join(compile_unit.FLAGS), ' '.join(compile_unit.SONY_FLAGS)]
    version_directory = os.path.join(compile_unit.compiler_directory(), 'lib', 'gcc-lib', 'ee', '2.95.3')
    paths = [os.path.join(version_directory, name) for name in ('cpp.exe', 'cc1plus.exe', 'cc1.exe', 'specs')]
    paths += [compile_unit.EE_AS, compile_unit.WIBO, compile_unit.__file__, compile_unit.delay_slots.__file__]
    sony = compile_unit.SONY_COMPILER if os.path.isdir(os.path.join(compile_unit.SONY_COMPILER, 'bin')) else compile_unit.LEGACY_SONY_COMPILER
    for directory, _, names in sorted(os.walk(sony)):
        paths += [os.path.join(directory, name) for name in sorted(names) if name.endswith('.exe') or name == 'specs']
    return sha(*parts, *[file_digest(path) for path in paths])


templates = {}
template_lock = threading.Lock()


def commands(language, assembler, options):
    """(cpp argv, compiler argv): the two commands the ee-gcc driver itself runs for these options, read from `ee-gcc -v`."""
    key = (language, assembler, options)
    with template_lock:
        if key not in templates:
            if assembler == 'sony29':
                directory = compile_unit.SONY_COMPILER if os.path.isdir(os.path.join(compile_unit.SONY_COMPILER, 'bin')) else compile_unit.LEGACY_SONY_COMPILER
            else:
                directory = compile_unit.compiler_directory()
            version = os.listdir(os.path.join(directory, 'lib', 'gcc-lib', 'ee'))[0]
            with tempfile.TemporaryDirectory(dir=STATE) as temporary:
                probe = os.path.join(temporary, 'verifyprobe.' + ('c' if language == 'c' else 'cpp'))
                open(probe, 'w').close()
                run = subprocess.run([compile_unit.WIBO, os.path.join(directory, 'bin', 'ee-gcc.exe'), '-v', '-x', language,
                                      f'-B{os.path.join(directory, "lib", "gcc-lib", "ee", version)}/', '-Iinclude', *options, '-S', probe, '-o', probe + '.s'],
                                     capture_output=True, text=True, cwd=ROOT, timeout=60)
            found = {}
            for line in run.stderr.split('\n'):
                words = line.split()
                if words and words[0].endswith('.exe'):
                    found[os.path.basename(words[0])] = words
            preprocessor = found['cpp.exe']
            compiler = found.get('cc1plus.exe') or found.get('cc1.exe')
            templates[key] = (preprocessor, compiler, probe)
        return templates[key]


def run_tool(arguments, cwd, timeout=60):
    for attempt in range(3):  # wibo now and then never returns under load
        try:
            return subprocess.run(arguments, capture_output=True, text=True, errors='replace', cwd=cwd, timeout=timeout)
        except subprocess.TimeoutExpired:
            if attempt == 2:
                raise


class CompileError(Exception):
    pass


class Compiler:
    def __init__(self):
        self.toolchain = toolchain_digest()
        self.counts = {'cpp': 0, 'compile': 0, 'cpp cached': 0, 'object cached': 0}
        self.lock = threading.Lock()
        self.asm_digests = {}

    def count(self, name):
        with self.lock:
            self.counts[name] += 1

    def cache_path(self, kind, key):
        return os.path.join(STATE, kind, key[:2], key)

    def load(self, kind, key):
        try:
            with open(self.cache_path(kind, key), encoding='utf-8') as handle:
                return json.load(handle)
        except (OSError, ValueError):
            return None

    def store(self, kind, key, value):
        path = self.cache_path(kind, key)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        temporary = f'{path}.{os.getpid()}.{threading.get_ident()}'
        with open(temporary, 'w', encoding='utf-8') as handle:
            json.dump(value, handle)
        os.replace(temporary, path)

    def gcc_options(self, tree, unit):
        if unit['assembler'] in ('sony29', 'sony29-01'):
            return (*compile_unit.SONY_FLAGS, *(unit['flags'] if unit['assembler'] == 'sony29' else ()))
        vu0 = unit['vu0'] or compile_unit.includes_vu0_helpers(tree.text(unit['path']))
        return (*compile_unit.FLAGS, *([compile_unit.VU0_FLAG] if vu0 else []), *([compile_unit.MOVE_FLAG] if unit['movables'] else []), *unit['flags'])

    def preprocess(self, tree, unit, eu, closure):
        """(preprocessed text, its normalised digest). Cached on the contents of the include closure."""
        options = self.gcc_options(tree, unit) + (('-DVERSION_EU',) if eu else ())
        key = sha(self.toolchain, unit['language'], unit['assembler'], options, unit['path'], *[part for path in closure for part in (path, tree.read(path) or b'')])
        cached = self.load('ii', key)
        if cached is not None:
            self.count('cpp cached')
            return cached
        assembler = 'sony29' if unit['assembler'] else None  # sony29-01 is preprocessed with the 991111b cpp, as a filter only
        preprocessor, _, probe = commands(unit['language'], assembler, options)
        with tempfile.TemporaryDirectory(dir=STATE) as temporary:
            output = os.path.join(temporary, 'unit.ii')
            arguments = [compile_unit.WIBO, preprocessor[0]] + [unit['path'] if word == probe else word for word in preprocessor[1:]]
            arguments[-1] = output
            result = run_tool(arguments, tree.root)
            if result.returncode or not os.path.exists(output):
                raise CompileError(result.stderr[-2000:])
            with open(output, encoding='utf-8', errors='surrogateescape') as handle:
                text = handle.read()
        value = {'text': text, 'normal': sha(normalised_preprocessed(text).encode('utf-8', 'surrogateescape'))}
        self.count('cpp')
        self.store('ii', key, value)
        return value

    def include_asm_text(self, text):
        return sorted(set(compile_unit.INCLUDE_ASM_MARKER.findall(text)))

    def compile(self, tree, unit, eu, closure):
        """The digest of the unit's object; the key is what cc1plus reads (the normalised preprocessed text) and the options."""
        preprocessed = self.preprocess(tree, unit, eu, closure)
        options = self.gcc_options(tree, unit)
        asm = ''
        if unit['kind'] == 'whole' and 'include_asm' in preprocessed['text']:
            path = os.path.join(ROOT, 'build', 'splat', '.split_stamp')
            asm = file_digest(path) + file_digest(os.path.join(ROOT, 'config', 'us', 'symbol_addrs.txt'))
        key = sha(self.toolchain, unit['language'], unit['assembler'], options, unit['path'], preprocessed['normal'], asm, eu if unit['assembler'] == 'sony29-01' else '')
        if unit['assembler'] == 'sony29-01':  # that build runs cpp itself: key on every input
            key = sha(key, *[tree.read(path) or b'' for path in closure])
        cached = self.load('obj', key)
        if cached is not None:
            self.count('object cached')
            return cached
        with tempfile.TemporaryDirectory(dir=STATE) as temporary:
            output = os.path.join(temporary, 'unit.o')
            if unit['assembler'] == 'sony29-01':
                if eu or not compile_unit.sony_01_available():
                    raise CompileError('sony29-01 unit: ' + ('no PAL build of it here' if eu else 'nothing runs Sony\'s Linux compiler (start Docker)'))
                ok, message = compile_unit.compile_object(unit['language'], os.path.join(tree.root, unit['path']), output, 'sony29-01', os.path.join(tree.root, 'include'), localize=False)
                if not ok:
                    raise CompileError(message[-2000:])
            else:
                self.backend(tree, unit, options, preprocessed['text'], temporary, output)
            value = object_digest(output)
        self.count('compile')
        self.store('obj', key, value)
        return value

    def backend(self, tree, unit, options, text, temporary, output):
        sony = unit['assembler'] == 'sony29'
        _, compiler, probe = commands(unit['language'], unit['assembler'] and 'sony29', options)
        preprocessed, assembly = os.path.join(temporary, 'unit.ii'), os.path.join(temporary, 'unit.s')
        with open(preprocessed, 'w', encoding='utf-8', errors='surrogateescape') as handle:
            handle.write(text)
        arguments = [compile_unit.WIBO, compiler[0]]
        words = iter(compiler[1:])
        for word in words:
            if word.endswith(('.ii', '.i')):
                arguments.append(preprocessed)
            elif word == '-o':
                next(words)
                arguments += ['-o', assembly]
            elif word == '-dumpbase':
                next(words)
                arguments += ['-dumpbase', os.path.splitext(os.path.basename(unit['path']))[0] + '.cc']
            else:
                arguments.append(word)
        result = run_tool(arguments, tree.root, 180)
        if result.returncode or not os.path.exists(assembly):
            raise CompileError(result.stderr[-2000:])
        with open(assembly, encoding='utf-8', errors='surrogateescape') as handle:
            source = handle.read()
        if sony:
            source = compile_unit.delay_slots.fill(source)
            directory = compile_unit.SONY_COMPILER if os.path.isdir(os.path.join(compile_unit.SONY_COMPILER, 'bin')) else compile_unit.LEGACY_SONY_COMPILER
            command = [compile_unit.WIBO, os.path.join(directory, 'ee', 'bin', 'as.exe'), *[flag for flag in compile_unit.SONY_FLAGS if flag.startswith(('-G', '-O'))], '-mabi=eabi']
        else:
            source = compile_unit.hoist_externs(compile_unit.expand_include_asm(source))
            command = [*compile_unit.assembler_command(), *[flag for flag in compile_unit.FLAGS if flag.startswith('-G')]]
        with open(assembly, 'w', encoding='utf-8', errors='surrogateescape') as handle:
            handle.write(source)
        result = run_tool([*command, '-o', output, assembly], temporary, 20)
        if result.returncode or not os.path.exists(output):
            raise CompileError(result.stderr[-2000:])


RANDOM_SUFFIX = re.compile(r'^(_GLOBAL_\$[ID]\$.*\.c(?:pp)?)[A-Za-z0-9]{6}$')


def object_digest(path):
    """Everything of an object the link reads: allocated sections, their relocations (by symbol) and the symbols it defines."""
    elf = elfmini.Elf.read(path)
    # gcc ends a static constructor's name in six characters that differ from run to run: they mean nothing
    symbols = [(RANDOM_SUFFIX.sub(r'\1', symbol[0]), *symbol[1:]) for symbol in elf.symbols()]
    with open(path, 'rb') as handle:
        data = handle.read()
    word = lambda at, width: int.from_bytes(data[at:at + width], 'little')
    table, entry_size = word(0x20, 4), word(0x2E, 2)
    sections, names, relocations, text = {}, {}, [], {}
    for index, section in enumerate(elf.sections):
        flags, kind, align = word(table + index * entry_size + 8, 4), word(table + index * entry_size + 4, 4), word(table + index * entry_size + 32, 4)
        if not flags & 2 or section['name'] in ('.reginfo',) or not section['size']:
            continue
        content = b'' if kind == 8 else data[section['offset']:section['offset'] + section['size']]
        name = section['name']
        sections[name] = [section['size'], align, hashlib.sha1(content).hexdigest()]
        names[index] = name
        if flags & 4:
            text[name] = content.hex()
    for index, name in names.items():
        for offset, kind, symbol_index in elf.relocations('.rel' + name):
            symbol_name, value, _, info, shndx = symbols[symbol_index][:5]
            if shndx == elfmini.SHN_UNDEF:
                target = ['extern', symbol_name]
            elif info & 0xF == 3:
                target = ['section', names.get(shndx, str(shndx))]
            else:
                target = ['defined', names.get(shndx, str(shndx)), value, symbol_name]
            relocations.append([name, offset, kind, target])
    defined = []
    for symbol_name, value, size, info, shndx in (symbol[:5] for symbol in symbols):
        if symbol_name and shndx != elfmini.SHN_UNDEF and info & 0xF != 3 and info & 0xF != 4 and not symbol_name.startswith(('$', '.')):
            where = 'common' if shndx == 0xFFF2 else names.get(shndx)
            if where:
                defined.append([symbol_name, where, value, size, info >> 4])
    return {'sections': sections, 'relocations': sorted(relocations), 'defined': sorted(defined), 'text': text}


# ---------------------------------------------------------------- symbols

ADDRESS_NAME = re.compile(r'^[A-Za-z]{1,6}_([0-9A-F]{8})$')


def symbol_table(tree, symbol_files_changed):
    """{name: address} of the lists link_image.py resolves names from, generated from the tree's own config/recovered."""
    found = {}
    path = os.path.join(ROOT, 'config', 'us', 'symbol_addrs.txt')
    with tempfile.TemporaryDirectory(dir=STATE) as temporary:
        if symbol_files_changed:
            for folder in ('recovered', 'names'):
                shutil.copytree(os.path.join(tree.root, 'config', folder), os.path.join(temporary, folder))
            path = os.path.join(temporary, 'symbol_addrs.txt')
            subprocess.run([sys.executable, os.path.join(tree.root, 'scripts', 'names', 'combine.py'), os.path.join(temporary, 'recovered')], check=True, capture_output=True)
            subprocess.run([sys.executable, os.path.join(tree.root, 'scripts', 'names', 'export_splat_symbols.py'),
                            os.path.join(temporary, 'recovered', 'sly2_combined_symbol_addrs.txt'), path], check=True, capture_output=True)
        for name, address, _ in tables.symbol_entries(path):
            found[name] = address
    for name, address, _ in tables.symbol_entries(os.path.join(ROOT, 'build', 'splat', 'undefined_syms_auto.txt')):
        found.setdefault(name, address)
    # the aliases a host port defines: gcc 2.95 names of matched functions, and names of a global with a file's address after it
    for table, name_column in (('config/us/host_aliases.tsv', 'symbol'), ('config/us/suffixed_globals.tsv', 'alias')):
        lines = tree.text(table).split('\n')
        header = lines[0].split('\t')
        for line in lines[1:]:
            row = dict(zip(header, line.split('\t')))
            if row.get('address'):
                found.setdefault(row[name_column], int(row['address'], 16))
    return found


def resolve(name, table):
    match = ADDRESS_NAME.match(name)
    return int(match.group(1), 16) if match else table.get(name)


def definitions_of(index):
    """{name: {unit keys that define it globally}}"""
    found = {}
    for key, digest in index.items():
        for name, *_ in digest['defined']:
            found.setdefault(name, set()).add(key)
    return found


def unit_address(name, index, units, definitions):
    """The retail address of a name a unit defines, when the unit's place says it: a whole file's functions, or a function unit's own."""
    for key in definitions.get(name, ()):
        kind, address = key[0], key[1]
        for symbol, section, value, _, _ in index[key]['defined']:
            if symbol != name or section != '.text':
                continue
            if kind == 'whole':
                return address + value
            if kind == 'function':
                own = units[key]['name']
                if name == own or name.startswith(own + '__') or value == 0:
                    return address
    return None


_retail = None


def retail_word(address):
    global _retail
    if _retail is None:
        with open(ELF_US, 'rb') as handle:
            _retail = handle.read()
    offset = 0x80 + address - 0x100000
    return int.from_bytes(_retail[offset:offset + 4], 'little')


def retail_target(unit, digest, section, offset, kind, name):
    """The address retail's own words give the relocation at `offset` of a unit's .text."""
    if section != '.text' or unit['kind'] not in ('function', 'whole'):
        return None
    start = unit['address']
    if unit['kind'] == 'function':
        own = [value for symbol, where, value, _, _ in digest['defined'] if where == '.text' and (symbol == unit['name'] or symbol.startswith(unit['name'] + '__'))]
        start -= own[0] if len(own) == 1 else 0
    content = bytes.fromhex(digest['text']['.text'])
    ours = lambda at: int.from_bytes(content[at:at + 4], 'little')
    if kind == 4:
        return (((retail_word(start + offset) & 0x3FFFFFF) << 2) - ((ours(offset) & 0x3FFFFFF) << 2)) & 0xFFFFFFFF
    if kind == 5:
        lows = [other for where, other, other_kind, target in digest['relocations'] if where == section and other_kind == 6 and other > offset and target[-1] == name]
        if not lows:
            return None
        signed = lambda value: value - 0x10000 if value & 0x8000 else value
        theirs = ((retail_word(start + offset) & 0xFFFF) << 16) + signed(retail_word(start + lows[0]) & 0xFFFF)
        mine = ((ours(offset) & 0xFFFF) << 16) + signed(ours(lows[0]) & 0xFFFF)
        return (theirs - mine) & 0xFFFFFFFF
    return None


def structural(digest):
    """The digest without the names a rename may change."""
    return {'sections': digest['sections'],
            # which symbol a site names, and whether this object defines it, is renames()'s and the symbol check's business
            'relocations': [[section, offset, kind, ['symbol'] if target[0] in ('extern', 'defined') else target] for section, offset, kind, target in digest['relocations']],
            'defined': sorted([where, value, size] for _, where, value, size, bind in digest['defined'] if bind)}


def function_start(digest, name):
    """object_files.function_offset on a digest."""
    offsets = [value for symbol, where, value, _, _ in digest['defined'] if where == '.text' and (symbol == name or symbol.startswith(name + '__'))]
    return offsets[0] if len(offsets) == 1 else 0


def places_of(digest):
    """{name: [(section, value)]} of the symbols an object defines."""
    found = {}
    for name, where, value, _, _ in digest['defined']:
        found.setdefault(name, []).append((where, value))
    return found


def moved_definitions(old_index, new_index):
    """The global names that some unit defined before and after the change, but nowhere in the same place."""
    def places(index):
        found = {}
        for key, digest in index.items():
            for name, where, value, _, bind in digest['defined']:
                if bind:
                    found.setdefault(name, set()).add((key, where, value))
        return found
    old, new = places(old_index), places(new_index)
    return sorted(name for name in set(old) & set(new) if not old[name] & new[name])


def difference(old, new):
    a, b = structural(old), structural(new)
    for name in sorted(set(a['sections']) | set(b['sections'])):
        if a['sections'].get(name) != b['sections'].get(name):
            detail = ''
            if name in old['text'] and name in new['text']:
                left, right = old['text'][name], new['text'][name]
                words = sum(left[at:at + 8] != right[at:at + 8] for at in range(0, max(len(left), len(right)), 8))
                detail = f', {words} words'
            return f'section {name} differs (size {a["sections"].get(name, [0])[0]} -> {b["sections"].get(name, [0])[0]}{detail})'
    if a['relocations'] != b['relocations']:
        return 'relocations differ'
    order = lambda digest: sorted(digest['relocations'], key=lambda row: row[:3])
    for left, right in zip(order(old), order(new)):
        if left[3][0] == right[3][0] == 'defined' and left[3][1:3] != right[3][1:3]:
            return f'the relocation at {left[0]}+{left[1]:#x} now points elsewhere in the object ({left[3][-1]} -> {right[3][-1]})'
    old_places, new_places = places_of(old), places_of(new)
    for name in sorted(set(old_places) & set(new_places)):
        if old_places[name] != new_places[name]:
            return f'symbol {name} moved within the object'
    if a['defined'] != b['defined']:
        return 'global symbols differ (added, removed or moved)'
    return None


def renames(old, new):
    """[(section, offset, kind, old target, new target)] of the sites that name another symbol, or one the object now does or does not
    define (the objects are structurally equal, so the sites line up)."""
    order = lambda digest: sorted(digest['relocations'], key=lambda row: row[:3])
    return [(left[0], left[1], left[2], left[3], right[3]) for left, right in zip(order(old), order(new))
            if left[3][0] in ('extern', 'defined') and (left[3][-1] != right[3][-1] or left[3][0] != right[3][0])]


def retail_names(index, units, wanted):
    """{name: address} that retail's words give the sites of the baseline's US objects that name a symbol of `wanted`; a name two sites
    place differently is left out."""
    found = {}
    for key, digest in index.items():
        for section, offset, kind, target in digest['relocations']:
            if target[0] == 'extern' and target[-1] in wanted and kind in (4, 5):
                address = retail_target(units[key], digest, section, offset, kind, target[-1])
                if address is not None:
                    found.setdefault(target[-1], set()).add(address)
    return {name: next(iter(values)) for name, values in found.items() if len(values) == 1}


def referenced(index):
    """{name: the first unit key that refers to it as a symbol of another object}."""
    found = {}
    for key, digest in index.items():
        for _, _, _, target in digest['relocations']:
            if target[0] == 'extern':
                found.setdefault(target[-1], key)
    return found


def unresolved(index, table, definitions):
    """The names referenced by an index that neither a symbol list nor a unit defines."""
    return {name for name in referenced(index) if resolve(name, table) is None and name not in definitions}


def newly_undefined(old_index, new_index, old_undefined, new_undefined):
    """{name: unit key of a site} of the names of `new_undefined` that the change made undefined. A name all of whose sites named a
    symbol that was already undefined before (at the same unit and offset) is an old problem under a new name."""
    found = {}
    candidates = new_undefined - old_undefined
    for key, digest in new_index.items():
        before = {(section, offset): target for section, offset, _, target in old_index.get(key, {}).get('relocations', [])}
        for section, offset, _, target in digest['relocations']:
            if target[0] == 'extern' and target[-1] in candidates:
                was = before.get((section, offset))
                if was is None or was[0] != 'extern' or was[-1] not in old_undefined:
                    found.setdefault(target[-1], key)
    return found


def split_names(index, units, names):
    """{name: addresses} of the undefined names of `names` that retail places differently at different sites: the link takes such a
    name's address from one object's words (link_image.py definitions()), so merging two names into one is a change."""
    found = {}
    for key, digest in index.items():
        for section, offset, kind, target in digest['relocations']:
            if target[0] == 'extern' and target[-1] in names and kind in (4, 5):
                address = retail_target(units[key], digest, section, offset, kind, target[-1])
                if address is not None:
                    found.setdefault(target[-1], set()).add(address)
    return {name: addresses for name, addresses in found.items() if len(addresses) > 1}


# ---------------------------------------------------------------- host syntax and cleanup rules

def host_error(tree, path):
    import check_host_syntax as host
    clang = host.clang()
    language = ['-x', 'c', '-std=gnu99'] if path.endswith('.c') else ['-x', 'c++', '-std=gnu++98']
    if path.startswith('include/'):
        command, text = [clang, '-x', 'c++', '-std=gnu++98', *host.FLAGS, '-'], '#include "%s"\n' % os.path.basename(path)
    else:
        command, text = [clang, *language, *host.FLAGS, '-include', 'types.h', path], None
    run = subprocess.run(command, cwd=tree.root, input=text, capture_output=True, text=True)
    for line in run.stderr.splitlines():
        match = re.search(r'error: (.*)', line)
        if match:
            return re.sub(r'\d{6,}', 'N', match.group(1))[:110]
    return '' if run.returncode == 0 else 'compiler failed'


def host_candidates(affected, units, different, tree):
    """Every affected unit and changed file, compiled or not: a host-only branch leaves retail's preprocessor output equal."""
    found = {units[key]['path'] for key in affected} | {path for path in different if path.startswith(('src/', 'include/'))}
    return sorted(path for path in found if tree.read(path) is not None)


def baseline_paths(old_units, new_units, renamed_files):
    """{current path: the path the same code had in the baseline}: a unit's by its address, another file's by git's rename detection."""
    found = dict(renamed_files)
    found.update({unit['path']: old_units[key]['path'] for key, unit in new_units.items() if key in old_units})
    return found


def host_gained(path, before_path, current_error, baseline_error):
    """The message for a host error the change brought, or None: `baseline_error(path)` is called only when the current side fails, and
    gives None for a file the baseline does not have."""
    if not current_error:
        return None
    before = baseline_error(before_path)
    if before is None or not before:
        return f'{path}: no longer compiles on a host: {current_error}'
    return None


def renamed_paths(base_commit, current_commit):
    """{new path: old path} of the files git sees as renamed (untracked new files are not seen)."""
    words = git('diff', '--name-status', '-M', '-z', '--diff-filter=R', base_commit, *([current_commit] if current_commit else [])).split('\0')
    return {words[at + 2]: words[at + 1] for at in range(0, len(words) - 2, 3)}


def added_lines(base, current_commit, changed):
    import check_cleanup
    arguments = ['diff', '-U0', '--diff-filter=AM', base] + ([current_commit] if current_commit else [])
    added = check_cleanup.parse_diff(git(*arguments))
    new_files = git('diff', '--name-only', '--diff-filter=A', base, *([current_commit] if current_commit else [])).split()
    if not current_commit:
        for path in git('ls-files', '--others', '--exclude-standard', '--', 'src', 'include').split():
            new_files.append(path)
            with open(os.path.join(ROOT, path), encoding='utf-8', errors='replace') as handle:
                added[path] = list(enumerate(handle.read().split('\n'), 1))
    return check_cleanup.check_lines(added) + check_cleanup.check_files(new_files), check_cleanup.warn_lines(added)


# ---------------------------------------------------------------- inputs git does not see

def lab_digests(root):
    """{path: digest} of what `make pal` reads from the lab, which git ignores: the registry's matched rows, their sources and what
    those include. Empty without a registry."""
    registry = os.path.join(root, 'data', 'matching', 'functions.tsv')
    if not os.path.isfile(registry):
        return {}
    tree = Tree(root)
    rows = [row for row in tables.read_tsv(registry) if row.get('status') == 'matched' and row.get('source')]
    found = {'data/matching/functions.tsv (matched rows)': sha(*sorted('\t'.join(row.get(key) or '' for key in ('address', 'name', 'size', 'source')) for row in rows))}
    headers = os.path.join('data', 'matching', 'include')
    pending = [os.path.normpath(row['source']) for row in rows]
    pending += [os.path.relpath(os.path.join(directory, name), root) for directory, _, names in os.walk(os.path.join(root, headers)) for name in names]
    while pending:
        path = pending.pop()
        if path in found or tree.read(path) is None:
            continue
        found[path] = sha(tree.read(path))
        for match in re.finditer(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"', without_comments(tree.text(path)), re.M):
            pending.append(os.path.normpath(os.path.join(os.path.dirname(path), match.group(1))))
    return found


def outside_git(root):
    """The inputs of the build that no commit records: `--prime` writes them down, a later run compares."""
    untracked = set(git('ls-files', '--others', '-z', '--', *DEPENDENCY_FILES).split('\0')[:-1])
    return {'toolchain': toolchain_digest(), 'dependencies': {path: file_digest(os.path.join(ROOT, path)) for path in sorted(untracked)}, 'lab': lab_digests(root)}


def outside_git_differences(recorded, now):
    """What to report when the inputs git does not see are not the ones `--prime` recorded."""
    if recorded is None:
        return ['nothing records the lab copies (data/matching) and tools that were verified: after make elf and make pal, run make verify-prime']
    found = []
    if recorded['toolchain'] != now['toolchain']:
        found.append('the compilers, assembler or default flags differ from the ones recorded by make verify-prime: run make elf and make pal')
    for group, meaning in (('lab', 'make pal reads it and it is not compiled here: run make pal'), ('dependencies', 'it decides what the build runs with: run make elf')):
        old, new = recorded[group], now[group]
        differing = sorted(path for path in set(old) | set(new) if old.get(path) != new.get(path))
        if differing:
            found.append(f'{len(differing)} files git does not track changed since make verify-prime ({", ".join(differing[:3])}{", ..." if len(differing) > 3 else ""}): {meaning}, then make verify-prime')
    return found


def load_record():
    try:
        with open(os.path.join(STATE, 'outside_git.json'), encoding='utf-8') as handle:
            return json.load(handle)
    except (OSError, ValueError):
        return None


# ---------------------------------------------------------------- main

def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--base', default='HEAD')
    parser.add_argument('--current', help='a commit to verify instead of the working tree')
    parser.add_argument('--tree', help='for controls: a directory holding a modified copy of the tree to verify instead of the working tree')
    parser.add_argument('--jobs', type=int, default=os.cpu_count())
    parser.add_argument('--prime', action='store_true', help='compile every baseline unit into the cache and stop')
    parser.add_argument('--only-us', action='store_true', help='skip PAL (the result is then partial and the exit status 1)')
    parser.add_argument('--no-lexical', action='store_true', help='for testing: skip the lexical filter of stage 2')
    parser.add_argument('--list', action='store_true', help='print the affected units and stop')
    arguments = parser.parse_args()
    begun = started = time.time()
    os.makedirs(STATE, exist_ok=True)
    failures, notes = [], []

    base, base_commit = export(arguments.base)
    if arguments.current:
        current, current_commit = export(arguments.current)
    else:
        current, current_commit = Tree(arguments.tree or ROOT), None
    changed = [] if arguments.prime else tree_differences(base, current) if arguments.tree else changed_files(base_commit, current_commit)
    stage('snapshot and diff', started)

    started = time.time()
    for path in changed:
        if TOOLING.match(path):
            failures.append(f'{path}: build tooling or linker input changed, not provable here: run make elf (and make pal)')
    symbol_files_changed = any(path.startswith(('config/recovered/', 'config/names/', 'scripts/names/combine.py', 'scripts/names/export_splat_symbols.py')) for path in changed)
    code = [path for path in changed if path.startswith(('src/', 'include/', 'nonmatching/')) and not path.endswith(('.md', '.tsv', '.vsm'))]
    positional = position_macros(base, current, code) if code else set()
    different = set(code) if arguments.no_lexical else {path for path in code if not lexically_same(base, current, path, positional)}
    stage('lexical filter', started)

    started = time.time()
    old_units, new_units = units_of(base), units_of(current)
    closures = {}

    def closure(tree, path):
        if (tree.root, path) not in closures:
            closures[tree.root, path] = tree.closure(path)
        return closures[tree.root, path]

    affected, included = [], set()
    for key, unit in new_units.items():
        if arguments.prime:
            break
        old = old_units.get(key)
        if old is None:
            failures.append(f'{unit["path"]}: new unit at {key[1]:#X} ({key[0]}): no baseline to compare with, run make elf')
            continue
        options_changed = options_of(old) != options_of(unit)
        moved = old['path'] != unit['path']
        if (old['name'], old['size']) != (unit['name'], unit['size']):
            if old['size'] != unit['size']:
                failures.append(f'{unit["path"]}: size in the manifest changed {old["size"]} -> {unit["size"]}: run make elf')
                continue
            options_changed = True
        paths, computed = closure(current, unit['path'])
        old_paths, old_computed = closure(base, old['path'])
        touched = different.intersection(paths) or different.intersection(old_paths)
        reshaped = [p for p in paths if p != unit['path']] != [p for p in old_paths if p != old['path']]
        if code:
            included.update(paths)
        if touched or options_changed or moved or reshaped or ((computed or old_computed) and different):
            affected.append(key)
    for key in old_units.keys() - new_units.keys():
        if not arguments.prime:
            failures.append(f'{old_units[key]["path"]}: unit at {key[1]:#X} ({key[0]}) removed: run make elf')
    unit_paths = {unit['path'] for unit in new_units.values()}
    skipped_outside = sorted(path for path in different if current.read(path) is not None and path not in included and path not in unit_paths)
    stage('unit selection', started)

    print(f'changed: {len(changed)} files; code: {len(code)}, of which {len(different)} differ in what the compiler reads')
    print(f'units: {len(new_units)}; affected: {len(affected)}')
    if skipped_outside:
        notes.append(f'{len(skipped_outside)} changed files that no compiled unit includes, not compiled: {", ".join(skipped_outside[:5])}{", ..." if len(skipped_outside) > 5 else ""}')
    if arguments.list:
        print('\n'.join(new_units[key]['path'] for key in affected))
        return 0

    compiler = Compiler()

    def uses_eu(tree, unit):
        return any(b'VERSION_EU' in (tree.read(path) or b'') for path in closure(tree, unit['path'])[0])

    versions = ['us'] + ([] if arguments.only_us else ['eu'])
    if arguments.only_us:
        failures.append('PAL not checked (--only-us)')

    def jobs_for(keys, units, tree):
        return [(key, version) for key in keys for version in versions
                if version == 'us' or uses_eu(tree, units[key]) or (key in old_units and uses_eu(base, old_units[key]))]

    errors = {}

    def build(tree, units, key, version):
        unit = units[key]
        return compiler.compile(tree, unit, version == 'eu', closure(tree, unit['path'])[0])

    def parallel(function, items):
        with concurrent.futures.ThreadPoolExecutor(arguments.jobs) as pool:
            return list(pool.map(function, items))

    def baseline_index(version):
        def one(key):
            try:
                return key, build(base, old_units, key, version if version == 'us' or uses_eu(base, old_units[key]) else 'us')
            except CompileError as error:
                errors[key, version] = str(error)
                return key, None
        return {key: digest for key, digest in parallel(one, list(old_units)) if digest}

    if arguments.prime:
        started = time.time()
        for version in versions:
            index = baseline_index(version)
            print(f'primed {len(index)} of {len(old_units)} baseline units ({version})')
        stage('prime', started)
        for (key, version), message in list(errors.items())[:20]:
            print(f'{old_units[key]["path"]} [{version}]: {message[:400]}')
        if not errors and not arguments.only_us:
            with open(os.path.join(STATE, 'outside_git.json'), 'w', encoding='utf-8') as handle:
                json.dump(outside_git(ROOT), handle)
            print('recorded the lab copies (data/matching) and tools as verified: prime only after make elf and make pal passed on them')
        print_times(begun, compiler)
        return 1 if errors else 0

    started = time.time()

    def preprocess_one(job):
        key, version = job
        eu = version == 'eu'
        unit, old = new_units[key], old_units[key]
        try:
            if unit['assembler'] != 'sony29-01' and options_of(old) == options_of(unit) and old['path'] == unit['path'] and compiler.gcc_options(base, old) == compiler.gcc_options(current, unit):
                left = compiler.preprocess(base, old, eu, closure(base, old['path'])[0])
                right = compiler.preprocess(current, unit, eu, closure(current, unit['path'])[0])
                if left['normal'] == right['normal'] and 'include_asm' not in right['text']:
                    return job, False
            return job, True
        except CompileError as error:
            failures.append(f'{unit["path"]} [{version}]: does not preprocess: {error}')
            return job, False

    jobs = jobs_for(affected, new_units, current)
    to_compile = [job for job, needed in parallel(preprocess_one, jobs) if needed]
    stage('preprocess', started)

    started = time.time()

    def compile_one(job):
        key, version = job
        try:
            old = build(base, old_units, key, version)
        except CompileError as error:
            failures.append(f'{old_units[key]["path"]} [{version}]: the baseline does not compile: {error}')
            return None
        try:
            new = build(current, new_units, key, version)
        except CompileError as error:
            failures.append(f'{new_units[key]["path"]} [{version}]: does not compile: {error}')
            return None
        return job, old, new

    results = [result for result in parallel(compile_one, to_compile) if result]
    stage('compile', started)

    started = time.time()
    renamed, vanished = [], False
    for (key, version), old, new in results:
        reason = difference(old, new)
        if not reason and key[0] == 'function' and function_start(old, old_units[key]['name']) != function_start(new, new_units[key]['name']):
            reason = f'the manifest name {new_units[key]["name"]} no longer finds the function in the object'
        if reason:
            failures.append(f'{new_units[key]["path"]} [{version}]: {reason}')
            continue
        renamed += [(key, version, old, new, row) for row in renames(old, new)]
        if {row[0] for row in old['defined'] if row[4]} - {row[0] for row in new['defined'] if row[4]}:
            vanished = True
    aliases_changed = any(path in ('config/us/host_aliases.tsv', 'config/us/suffixed_globals.tsv') for path in changed)
    if renamed or vanished or symbol_files_changed or aliases_changed:
        old_table = symbol_table(base, symbol_files_changed)
        new_table = symbol_table(current, symbol_files_changed)
        notes.append('symbol names changed: indexing every baseline unit (slow unless primed)')
        fresh = {(key, version): new for (key, version), old, new in results}
        indexes = {}
        for version in versions:
            old_index = baseline_index(version)
            new_index = dict(old_index)
            new_index.update({key: digest for (key, v), digest in fresh.items() if v == version})
            if version == 'eu':  # a unit without VERSION_EU was compiled once: its PAL object is the US one
                new_index.update({key: digest for (key, v), digest in fresh.items() if v == 'us' and not uses_eu(current, new_units[key])})
            missing = [key for key in old_units if key not in old_index]
            if missing:
                failures.append(f'{len(missing)} baseline units did not compile ({version}): symbols not fully checked')
            indexes[version] = old_index, new_index, definitions_of(old_index), definitions_of(new_index)
        # an address is a property of the name, so both versions are judged by what US says of it: retail's words and the units' places
        us_old, us_new, us_old_definitions, us_new_definitions = indexes['us']
        evidence = retail_names(us_old, old_units, {old[-1] for _, _, _, _, row in renamed for old in [row[3]]})

        def address(name, table, index, units, definitions):
            found = resolve(name, table)
            return found if found is not None else unit_address(name, index, units, definitions)

        already_undefined = {}
        for version in versions:
            old_index, new_index, old_definitions, new_definitions = indexes[version]
            old_undefined = unresolved(old_index, old_table, old_definitions)
            new_undefined = unresolved(new_index, new_table, new_definitions)
            already_undefined[version] = old_undefined
            lost = newly_undefined(old_index, new_index, old_undefined, new_undefined)
            for name in sorted(lost)[:40]:
                failures.append(f'[{version}] {name}: referenced (by {new_units[lost[name]]["path"]}), and no unit or symbol list defines it any more')
            if len(lost) > 40:
                failures.append(f'[{version}] {len(lost) - 40} more names no unit or symbol list defines any more')
            carried = new_undefined - old_undefined - set(lost)
            merged = carried | {row[4][-1] for _, v, _, _, row in renamed if v == version and row[3][-1] != row[4][-1] and row[4][-1] in new_undefined}
            for name, addresses in sorted(split_names(new_index, new_units, merged).items()):
                if name in split_names(old_index, old_units, {name}):
                    continue
                failures.append(f'[{version}] {name}: one undefined name now stands for several addresses ({", ".join(f"{a:#X}" for a in sorted(addresses))})')
            if carried:
                notes.append(f'[{version}] {len(carried)} renamed names were undefined before the change too (not counted)')
            for name in moved_definitions(old_index, new_index)[:40]:
                failures.append(f'[{version}] {name}: now defined at another place (two names exchanged or reused)')
            users = referenced(new_index)
            for name in sorted(users):
                before, after = resolve(name, old_table), resolve(name, new_table)
                if before is not None and after is not None and before != after:
                    failures.append(f'[{version}] {name}: symbol list address changed {before:#X} -> {after:#X}')
        seen = set()
        for key, version, old, new, (section, offset, kind, old_target, new_target) in renamed:
            old_name, new_name = old_target[-1], new_target[-1]
            if kind == 6:
                continue
            where = f'{new_units[key]["path"]} [{version}]: {old_name} -> {new_name}'
            if new_target[0] == 'defined':
                # the site now binds inside its own object: the link puts that where the object goes, so only a whole file's is provable
                if version != 'us':
                    continue  # the US build of this unit judges the same site
                unit = new_units[key]
                actual = unit['address'] + new_target[2] if unit['kind'] == 'whole' and new_target[1] == '.text' else unit_address(new_name, us_new, new_units, {new_name: {key}})
            elif resolve(new_name, new_table) is None and new_name not in indexes[version][3]:
                if old_name in already_undefined[version]:
                    continue  # undefined before under its old name: split_names() above holds it to one address
                failures.append(f'{where}: no unit or symbol list defines {new_name}')
                continue
            else:
                actual = address(new_name, new_table, us_new, new_units, us_new_definitions)
            if old_target[0] == 'defined' and old_units[key]['kind'] == 'whole' and old_target[1] == '.text' and version == 'us':
                expected = old_units[key]['address'] + old_target[2]
            else:
                expected = address(old_name, old_table, us_old, old_units, us_old_definitions)
            if expected is None:
                expected = evidence.get(old_name)
            if actual is not None and expected is not None:
                if actual != expected:
                    message = f'{where}: {expected:#X} became {actual:#X}: another address'
                    if message not in seen:
                        seen.add(message)
                        failures.append(message)
            elif old_target[0] == 'defined' or new_target[0] == 'defined' or indexes[version][2].get(old_name, set()) != indexes[version][3].get(new_name, set()) or not indexes[version][3].get(new_name):
                failures.append(f'{where}: cannot prove they are the same address')
    stage('compare and symbols', started)

    started = time.time()
    host_paths = host_candidates(affected, new_units, different, current)
    import check_host_syntax as host
    host_paths = [path for path in host_paths if not path.startswith(host.SKIPPED_DIRECTORIES) and os.path.basename(path) not in host.HEADERS_NOT_HOST
                  and (path.startswith('src/') or (path.startswith('include/') and path.endswith('.h')))]
    if host.clang():
        clang_version = subprocess.run([host.clang(), '--version'], capture_output=True, text=True).stdout

        def cached_host_error(tree, path):
            key = sha(VERSION, 'host', clang_version, ' '.join(host.FLAGS), path, *[part for included_path in closure(tree, path)[0] for part in (included_path, tree.read(included_path) or b'')],
                      tree.read('include/types.h') or b'')
            found = compiler.load('host', key)
            if found is None:
                found = [host_error(tree, path)]
                compiler.store('host', key, found)
            return found[0]

        before = baseline_paths(old_units, new_units, {} if arguments.tree else renamed_paths(base_commit, current_commit))
        errors_now = parallel(lambda p: cached_host_error(current, p), host_paths)
        baseline_error = lambda p: None if base.read(p) is None else cached_host_error(base, p)
        judged = parallel(lambda pair: host_gained(pair[0], before.get(pair[0], pair[0]), pair[1], baseline_error), list(zip(host_paths, errors_now)))
        failures += [message for message in judged if message]
    else:
        failures.append('host syntax not checked: no clang')
    stage('host syntax', started)

    started = time.time()
    problems, warnings = ([], []) if arguments.tree else added_lines(base_commit, current_commit, changed)
    failures += problems
    stage('cleanup rules', started)

    started = time.time()
    if arguments.current:
        notes.append('a commit was verified: the lab copies (data/matching), which make pal reads, were not looked at')
    else:
        # a control tree with its own lab copies is judged on those
        lab_root = arguments.tree if arguments.tree and os.path.isdir(os.path.join(arguments.tree, 'data', 'matching')) else ROOT
        failures += outside_git_differences(load_record(), outside_git(lab_root))
    stage('inputs outside git', started)

    if not arguments.current:
        moved = [path for path, content in list(current.files.items()) if content != Tree(current.root).read(path)]
        if moved:
            failures.append(f'{len(moved)} files changed while this ran ({moved[0]}, ...): run it again')
    print(f'preprocessed: {len(jobs)} unit builds considered, {len(to_compile)} compiled and compared, {len(jobs) - len(to_compile)} proved by equal preprocessor output')
    print(f'host syntax: {len(host_paths)} files; cleanup: {len(problems)} problems, {len(warnings)} warnings')
    others = [path for path in changed if path not in code and not TOOLING.match(path)]
    if others:
        read = [p for p in others if p in OPTION_TABLES or p.startswith(('config/recovered/', 'config/names/'))]
        print(f'not compiled: {len(others)} other changed files ({len(read)} of them read as options, unit lists or names; the rest are docs, reports or tools no unit reads; '
              'their own checks are make check)')
    for note in notes[:20]:
        print('note:', note)
    for line in warnings[:10]:
        print(line)
    print_times(begun, compiler)
    if failures:
        print(f'NOT VERIFIED: {len(failures)} problems')
        for line in failures[:60]:
            print(' ', line[:600])
        return 1
    print('VERIFIED: US and PAL objects unchanged')
    return 0


def print_times(begun, compiler):
    print('time: ' + ', '.join(f'{name} {seconds:.1f}s' for name, seconds in times) + f', total {time.time() - begun:.1f}s')
    print('work: ' + ', '.join(f'{name} {number}' for name, number in compiler.counts.items()) + f'; load {os.getloadavg()[0]:.1f}')


if __name__ == '__main__':
    sys.exit(main())
