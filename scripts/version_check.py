#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""version_check.py [--other work/elf/SCES_525.29] [--jobs N] [--limit N] - does the C of a matched US function reproduce the other version's code?

  .venv/bin/python scripts/version_check.py        (after scripts/pair_versions.py: it reads config/eu/map.tsv)

Each matched function (data/matching/functions.tsv, status `matched`) is compiled the way try.py compiles it, with -DVERSION_EU, and compared with the
function that config/eu/map.tsv pairs it with in the other executable (a function inside a whole file, src/MANIFEST.tsv `whole_file`, is
read from that file's object at its offset instead, the file compiled once as `make elf` compiles it): the fields the object relocates (the targets of calls, the
%hi/%lo of an address) are masked on both sides, the rest must be equal. A score of 0 means the same C gives the other version's
instructions. What the masked fields point at is checked next, by symbol: the same source compiled for US and joined to retail's US words
gives every symbol's US address, the other version's object and words give its address there. A call must reach the function
config/eu/map.tsv pairs with the US one, a US data address must have one counterpart (config/eu/addresses.tsv, the majority of the sites
that name the same symbol and offset in both versions), a symbol must have one address in the other version whatever offsets it is used with,
and the object's own .rodata (jump tables, constants) must hold what the other executable holds there.

Writes config/eu/c_status.tsv (us_address, name, other_address, pair status, score, addresses: `ok`, the number of mismatching sites, or empty
without a score) and prints the counts, then one line per mismatching site."""
import argparse
import concurrent.futures
import csv
import hashlib
import os
import pickle
import re
import sys
import types
from collections import Counter, namedtuple

LAB = os.path.abspath(os.path.dirname(os.path.abspath(__file__)))
while not os.path.isfile(os.path.join(LAB, 'configure.py')):
    LAB = os.path.dirname(LAB)
sys.path.insert(0, os.path.join(LAB, 'scripts', 'matching'))
sys.path.insert(0, os.path.join(LAB, 'scripts', 'build'))
sys.path.insert(0, os.path.join(LAB, 'scripts'))
from elftools.elf.elffile import ELFFile  # noqa: E402
import tables  # noqa: E402
import compile_unit  # noqa: E402
from asm_units import whole_files  # noqa: E402
import make_whole_files  # noqa: E402
import scorer  # noqa: E402
from progress import Progress  # noqa: E402

compare = scorer.compare
PAL_FLAGS = ['-DVERSION_EU']  # PAL's branch of the shared source (AGENTS.md "PAL source")


US_ELF = os.path.join(LAB, 'work', 'elf', 'SCUS_973.16')


def address_of(hi_word, lo_word):
    """The address a lui/lo pair forms (an ori zero-extends its immediate, every other consumer sign-extends it)."""
    low = lo_word & 0xFFFF
    if lo_word >> 26 != 0x0D and low >= 0x8000:
        low -= 0x10000
    return ((hi_word & 0xFFFF) << 16) + low & 0xFFFFFFFF


def compared_size(object_path, symbol, size, resized=False):
    """The bytes to compare in the other version: the US size, or the compiled function's when the other version's code is longer (or, for
    a pair found by alignment, `resized`, whenever they differ: it may be shorter)."""
    for name in (symbol, None):
        try:
            compiled = 4 * len(compare.read_object_function(object_path, name)[1])
            return compiled if resized else max(size, compiled)
        except SystemExit:
            continue
    return size


Site = namedtuple('Site', 'kind symbol addend address holds')  # kind: `call` (jal/j), `data` (%hi/%lo pair) or `local` (the object's own section)


def static_symbols(object_path):
    """The names only this object sees: another file may use the same one for something else."""
    with open(object_path, 'rb') as handle:
        return {symbol.name for symbol in ELFFile(handle).get_section_by_name('.symtab').iter_symbols() if symbol['st_info']['bind'] == 'STB_LOCAL' and symbol.name}


def rodata_holds(object_path, start, addend, target, address, size, elf):
    """Whether the executable holds at `target` what the object's .rodata holds at `addend`: a jump table or a constant, a string whole."""
    if not compare.rodata_matches(object_path, start, addend, target, address, size, elf):
        return False
    with open(object_path, 'rb') as handle:
        text = ELFFile(handle).get_section_by_name('.rodata').data()[addend:].split(b'\0')[0]
    if len(text) < 4 or any(byte >= 0x80 for byte in text):
        return True
    first = target & ~3
    words = compare.read_target_words(elf, first, len(text) + 8 & ~3)
    return b''.join(word.to_bytes(4, 'little') for word in words)[target - first:].startswith(text + b'\0')


def sites(object_path, symbol, address, size, elf, scope):
    """[Site] of the relocation sites of the object's function, `address` read from the words `elf` has at the function's `address`; None when
    those words are not the object's (relocated fields aside), since a site then says nothing. `holds` is False for a `local` site where the
    executable does not have what the object's section holds. `scope` names the source: it qualifies the symbols only this object sees."""
    _, object_words, relocations, start = compare.read_object_function(object_path, symbol)
    object_words = compare.strip_trailing_nops(object_words)
    words = compare.read_target_words(elf, address, 4 * len(object_words))
    masks = [compare.MASK_BY_RELOCATION_TYPE.get(relocations[index][0], 0xFFFFFFFF) if index in relocations else 0xFFFFFFFF for index in range(len(object_words))]
    if len(words) != len(object_words) or any((ours ^ theirs) & mask for ours, theirs, mask in zip(object_words, words, masks)):
        return None
    found, high_of, static = [], {}, static_symbols(object_path)
    for index in sorted(relocations):
        kind, name = relocations[index]
        label = f'{name} ({scope})' if name in static else name
        if kind == 4:  # R_MIPS_26
            found.append(Site('call', label, (object_words[index] & 0x03FFFFFF) << 2, (words[index] & 0x03FFFFFF) << 2, True))
        elif kind == 5:  # R_MIPS_HI16
            high_of[name] = index
        elif kind == 6:  # R_MIPS_LO16; before any %hi of its symbol (the lui sits later, in a delay slot) it belongs to the next one
            high = high_of.get(name, next((later for later in sorted(relocations) if later > index and relocations[later] == (5, name)), None))
            if high is None:
                found.append(Site('local', name, 0, 0, False))
                continue
            addend, target = address_of(object_words[high], object_words[index]), address_of(words[high], words[index])
            if name == '.text':  # a label inside the function
                found.append(Site('local', name, addend - start, target, target == address + addend - start))
            elif name.startswith('.'):
                found.append(Site('local', name, addend, target, name == '.rodata' and rodata_holds(object_path, start, addend, target, address, max(size, 4 * len(words)), elf)))
            else:
                found.append(Site('data', label, addend, target, True))
    return found


def symbol_bases(us_sites):
    """{symbol: US address} from the US sites of one or more functions; a symbol two sites place differently is left out."""
    bases = {}
    for site in us_sites:
        if site.kind != 'local':
            bases.setdefault(site.symbol, set()).add(site.address - site.addend & 0xFFFFFFFF)
    return {symbol: found.pop() for symbol, found in bases.items() if len(found) == 1}


def data_pairs(us_sites, other_sites):
    """[(US address, other address)] of the data sites that name the same symbol and offset in both versions, and of the object's own data (its
    offsets move with the constants before it) in order, when both versions use as many."""
    there = {(site.symbol, site.addend): site.address for site in us_sites if site.kind == 'data'}
    pairs = [(there[site.symbol, site.addend], site.address) for site in other_sites if site.kind == 'data' and (site.symbol, site.addend) in there]
    own, other_own = (sorted({(site.symbol, site.addend, site.address) for site in found if site.kind == 'local' and site.holds}) for found in (us_sites, other_sites))
    if len(own) == len(other_own):
        pairs += [(mine[2], theirs[2]) for mine, theirs in zip(own, other_own)]
    return pairs


def majority(pairs):
    """{key: Counter of its values} and {key: its most common value}."""
    votes = {}
    for key, value in pairs:
        votes.setdefault(key, Counter())[value] += 1
    return votes, {key: counter.most_common(1)[0][0] for key, counter in votes.items()}


def wrong_sites(us_sites, other_sites, all_bases, pair_of, consensus, placed):
    """[(Site, expected address or None)] of the sites that do not point at the counterpart of what the source names. `all_bases` places the symbols
    this function only uses in the other version, `placed` is {symbol: its address in the other version}."""
    bases = {**all_bases, **symbol_bases(us_sites)}
    paired = {(site.symbol, site.addend) for site in us_sites if site.kind == 'data'}
    wrong = []
    for site in other_sites:
        if site.kind == 'local':
            if not site.holds:
                wrong.append((site, None))
            continue
        us_target = bases[site.symbol] + site.addend if site.symbol in bases else None
        expected = [pair_of.get(us_target), placed[site.symbol] + site.addend if site.symbol in placed else None]
        if (site.symbol, site.addend) in paired:  # another offset may be another member where the layouts differ: `placed` checks it
            expected.append(consensus.get(us_target))
        wrong += [(site, address) for address in expected if address is not None and address != site.address][:1]
    return wrong


def whole_rows(manifest_path=None):
    """{address: (whole file, start of its range)} of the matched functions inside a whole file (src/MANIFEST.tsv `whole_file`): the whole
    file is their source."""
    starts = {file: start for start, _, file in whole_files()}
    path = manifest_path or os.path.join(LAB, 'src', 'MANIFEST.tsv')
    found = {}
    for row in tables.read_tsv(path):
        if row.get('whole_file') and row['whole_file'] in starts:
            found[int(row['address'], 16)] = (row['whole_file'], starts[row['whole_file']])
    return found


def compile_functions(source, path, address, include, flags):
    """{offset: symbol} of `source` compiled for the function or whole file at `address`, or None when it does not compile."""
    ok, _ = compile_unit.compile_object('c' if source.endswith('.c') else 'c++', source, path, assembler=compile_unit.assembler_for(address), include=include,
                                        localize=False, vu0=compile_unit.vu0_for(address), movables=compile_unit.movables_for(address),
                                        flags=[*compile_unit.flags_for(address), *flags])
    return make_whole_files.function_symbols(path) if ok else None


def us_object(path):
    """Where the US object of the same source goes."""
    return path[:-len('.o')] + '-us.o'


def compile_whole(file, start):
    """(object path, {offset: symbol}, {US offset: symbol}) of a whole file compiled as `make elf` compiles it (INCLUDE_ASM from build/splat),
    once for the other version and once for US, or (None, {}, {})."""
    os.makedirs(scorer.BUILD, exist_ok=True)
    path = os.path.join(scorer.BUILD, f'whole-{start:06X}-{os.getpid()}.o')
    source = os.path.join(LAB, 'src', file)
    us_symbols = compile_functions(source, us_object(path), start, None, [])
    symbols = compile_functions(source, path, start, None, PAL_FLAGS)
    return (path, symbols, us_symbols) if symbols is not None and us_symbols is not None else (None, {}, {})


def object_symbol(symbols, us_symbols, offset):
    """The symbol, in the other version's object, of the function US has at `offset`: found by the name the US build gives it there, since
    the other version's branch may change the sizes before it or add functions of its own."""
    name = us_symbols.get(offset)
    if name in symbols.values():
        return name
    for prefix in ('_GLOBAL_$I$', '_GLOBAL_$D$'):  # named after the file's first global, which the other version may change
        if name and name.startswith(prefix):
            found = [symbol for symbol in symbols.values() if symbol.startswith(prefix)]
            return found[0] if len(found) == 1 else None
    return None


def check(row, other_address, other_elf, whole=None, resized=False):
    """(score, US sites, other version's sites) of the function's own source against both executables; the score is None when it does not
    compile or compare, the sites of a version are None when its code is not the object's.
    `whole` is (object, symbols, US symbols, start) for a function inside a whole file: see object_symbol."""
    address, size = int(row['address'], 16), int(row['size'])
    if whole is not None:
        path, symbols, us_symbols, start = whole
        return compare_versions(path, symbols, us_symbols, address - start, row, other_address, other_elf, resized) if path else (None, None, None)
    source = os.path.join(LAB, row['source'])
    if not os.path.isfile(source):
        return None, None, None
    os.makedirs(scorer.BUILD, exist_ok=True)
    path = os.path.join(scorer.BUILD, f'v{address:06X}-{os.getpid()}-{next(scorer._counter)}.o')
    try:
        symbols = compile_functions(source, path, address, scorer.INCLUDE, PAL_FLAGS)
        us_symbols = compile_functions(source, us_object(path), address, scorer.INCLUDE, [])
        if symbols is None or us_symbols is None:
            return None, None, None
        return compare_versions(path, symbols, us_symbols, None, row, other_address, other_elf, resized)
    finally:
        for output in (path, us_object(path)):
            for leftover in (output, output + '.tmp', output + '.s'):
                if os.path.exists(leftover):
                    os.remove(leftover)


def function_named(object_path, *names):
    """The name of the object's function that the first of `names` finds (None: its only function), or None."""
    for name in names:
        try:
            return compare.read_object_function(object_path, name)[0]
        except SystemExit:
            continue
    return None


def compare_versions(path, symbols, us_symbols, offset, row, other_address, other_elf, resized):
    """check() for the function at `offset` of a whole file's objects, or (None) for the one a source of its own holds, the two objects compiled."""
    address, size = int(row['address'], 16), int(row['size'])
    if offset is None:
        us_symbol = function_named(us_object(path), row['name'], None)
        symbol = us_symbol if us_symbol in symbols.values() else function_named(path, row['name'], None)
        symbol = symbol or object_symbol(symbols, us_symbols, 0)
    else:
        us_symbol, symbol = us_symbols.get(offset), object_symbol(symbols, us_symbols, offset)
    if symbol is None:
        return None, None, None
    arguments = types.SimpleNamespace(object=path, address=other_address, elf=other_elf, symbol=symbol, size=compared_size(path, symbol, size, resized), export=None, quiet=True, symbols=None)
    try:
        score, scope = scorer.score_of(compare.compare(arguments)), f'{address - (offset or 0):#x}'
        return score, sites(us_object(path), us_symbol, address, size, US_ELF, scope), sites(path, symbol, other_address, size, other_elf, scope)
    except SystemExit:
        return None, None, None


CACHE_PATH = os.path.join(LAB, 'work', 'matching', 'pal_cache.pkl')


def file_digest(path):
    """sha1 of a file's bytes, 'missing' without one; each file is read once per run."""
    if path not in _digests:
        try:
            with open(path, 'rb') as handle:
                _digests[path] = hashlib.sha1(handle.read()).hexdigest()
        except OSError:
            _digests[path] = 'missing'
    return _digests[path]


_digests, _includes = {}, {}
# a comment or a literal, whichever starts first: a `/*` inside a // comment or a string opens nothing
COMMENT_OR_LITERAL = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)


def without_comments(text):
    """The source with splices joined and each comment replaced by a space."""
    return COMMENT_OR_LITERAL.sub(lambda match: ' ' if match.group(0).startswith('/') else match.group(0), text.replace('\r\n', '\n').replace('\\\n', ''))


def direct_includes(path, include):
    """(files `path` includes, True when an include cannot be read from the text). Every branch of every #if counts."""
    if (path, include) not in _includes:
        with open(path, encoding='utf-8', errors='replace') as handle:
            text = without_comments(handle.read())
        found, computed = [], False
        for match in re.finditer(r'^[ \t]*#[ \t]*(?:include|include_next|import)[ \t]*(.*)$', text, re.M):
            target = re.match(r'(["<])([^">]+)[">]', match.group(1).strip())
            if not target:
                computed = True
                continue
            places = ([os.path.dirname(path)] if target.group(1) == '"' else []) + [include]
            for place in places:
                candidate = os.path.normpath(os.path.join(place, target.group(2)))
                if os.path.isfile(candidate):
                    found.append(candidate)
                    break
        _includes[path, include] = (found, computed)
    return _includes[path, include]


def sources_digest(source, include):
    """A digest of the source and of every file it includes, by content (all of `include` when an #include is computed)."""
    seen, pending = set(), [source]
    while pending:
        path = pending.pop()
        if path in seen:
            continue
        seen.add(path)
        found, computed = direct_includes(path, include)
        pending += found
        if computed:
            pending += [os.path.join(folder, name) for folder, _, names in os.walk(include) for name in names]
    return hashlib.sha1(''.join(f'{os.path.relpath(path, LAB)}\0{file_digest(path)}\n' for path in sorted(seen)).encode()).hexdigest()


def cache_context():
    """What every cached result depends on besides the function itself: the toolchain, this script and the compare code, and the two
    executables. Headers are not here: row_key holds the ones its source includes."""
    version = os.path.join(compile_unit.compiler_directory(), 'lib', 'gcc-lib', 'ee', '2.95.3')
    paths = [os.path.abspath(__file__), compare.__file__, compile_unit.__file__, compile_unit.delay_slots.__file__, make_whole_files.__file__,
             compile_unit.EE_AS, compile_unit.WIBO, compile_unit.OBJCOPY, US_ELF]
    paths += [os.path.join(version, name) for name in ('cpp.exe', 'cc1plus.exe', 'cc1.exe', 'specs')]
    for directory in (compile_unit.SONY_COMPILER, compile_unit.LEGACY_SONY_COMPILER):
        paths += sorted(os.path.join(folder, name) for folder, _, names in os.walk(directory) for name in names if name.endswith('.exe'))
    environment = [os.environ.get(name, '') for name in ('COMPILE_FLAGS', 'SONY_COMPILE_FLAGS', 'EE_AS_ARGS', 'EE_GCC_DIR', 'TRY_VU0', 'TRY_VU0_FLAG', 'TRY_FLAGS', 'TRY_MOVABLES', 'SONY_DELAY_SLOTS')]
    return hashlib.sha1(repr((PAL_FLAGS, compile_unit.FLAGS, compile_unit.SONY_FLAGS, environment, [file_digest(path) for path in paths])).encode()).hexdigest()


def row_key(context, row, other_address, other_elf, whole_file):
    """The cache key of one matched function: the context, its source and what that includes (the whole file's for a function inside
    one, with the split assembly it names), the other executable, and the flags it is compiled with."""
    address = int(row['address'], 16)
    path = os.path.join(LAB, 'src', whole_file[0]) if whole_file else os.path.join(LAB, row['source'])
    start = whole_file[1] if whole_file else address
    if not os.path.isfile(path):
        return None
    include = os.path.join(LAB, 'include') if whole_file else scorer.INCLUDE
    with open(path, 'rb') as handle:
        source = handle.read()
    assembly = []
    for named in re.findall(rb'INCLUDE_ASM\(\s*(0[xX][0-9A-Fa-f]+)\s*\)', source):
        lines = compile_unit.splat_functions().get(int(named, 16))
        assembly.append(None if lines is None else hashlib.sha1(''.join(lines).encode()).hexdigest())
    digest = hashlib.sha1(context.encode())
    for part in (sources_digest(path, include), repr(assembly), file_digest(other_elf), repr(whole_file),
                 f"{row['name']}\0{row['size']}\0{address}\0{other_address}\0{start}",
                 repr((compile_unit.assembler_for(start), compile_unit.vu0_for(start), compile_unit.movables_for(start), tuple(compile_unit.flags_for(start))))):
        digest.update(part.encode() + b'\0')
    return digest.hexdigest()


def load_cache(path):
    """{key: result}; a result without a score (a run that failed: a missing file, a hung tool) is never kept."""
    try:
        with open(path, 'rb') as handle:
            return {key: result for key, result in pickle.load(handle).items() if result[0] is not None}
    except (OSError, EOFError, pickle.UnpicklingError, AttributeError, TypeError):
        return {}


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--other', default=os.path.join(LAB, 'work', 'elf', 'SCES_525.29'))
    parser.add_argument('--map', default=os.path.join(LAB, 'config', 'eu', 'map.tsv'))
    parser.add_argument('--out', default=os.path.join(LAB, 'config', 'eu', 'c_status.tsv'))
    parser.add_argument('--jobs', type=int, default=os.cpu_count())
    parser.add_argument('--cache', default=CACHE_PATH)
    parser.add_argument('--limit', type=int, default=0, help='only the first N matched functions (to try it)')
    arguments = parser.parse_args()
    if not compare:
        sys.exit('needs rabbitizer and pyelftools: run with .venv/bin/python')
    pairs = {int(row['us_address'], 16): row for row in csv.DictReader(open(arguments.map, encoding='utf-8'), delimiter='\t') if row['other_address']}
    inside = whole_rows()
    ranges = [(start, end) for start, end, _ in whole_files()]
    # a matched function inside a whole file counts once the whole file holds it (export_src.py publishes nothing else for it)
    rows = [row for row in csv.DictReader(open(scorer.REGISTRY, encoding='utf-8'), delimiter='\t') if row['status'] == 'matched' and row['source']
            and (int(row['address'], 16) in inside or not any(start <= int(row['address'], 16) < end for start, end in ranges))]
    rows.sort(key=lambda row: int(row['address'], 16))
    if arguments.limit:
        rows = rows[:arguments.limit]
    context = cache_context()
    cache = load_cache(arguments.cache)
    keys = {}
    for row in rows:
        address = int(row['address'], 16)
        if address in pairs:
            keys[address] = row_key(context, row, int(pairs[address]['other_address'], 16), arguments.other, inside.get(address))
    stale = [row for row in rows if int(row['address'], 16) in pairs and keys.get(int(row['address'], 16)) not in cache]
    needed = sorted({inside[int(row['address'], 16)] for row in stale if int(row['address'], 16) in inside})
    with concurrent.futures.ThreadPoolExecutor(arguments.jobs) as pool:
        wholes = dict(zip(needed, pool.map(lambda entry: compile_whole(*entry), needed)))
    print(f'version-check: {len(rows) - len(stale)} of {len(rows)} results cached, {len(stale)} to compile ({len(needed)} whole files)')
    progress = Progress(len(rows), 'version-check')
    fresh = {}

    def work(row):
        address = int(row['address'], 16)
        pair = pairs.get(address)
        name = row['address'][2:]
        progress.begin(name)
        key = keys.get(address)
        if pair and key in cache:
            result = fresh[key] = cache[key]
        else:
            whole = (*wholes[inside[address]], inside[address][1]) if pair and address in inside else None
            result = check(row, int(pair['other_address'], 16), arguments.other, whole, pair['status'] in ('aligned', 'manual')) if pair else (None, None, None)
            if pair and key is not None and result[0] is not None:
                fresh[key] = result
        progress.tick(f'{name}: {result[0]}', name)
        return (row, pair, *result)

    results = []
    with concurrent.futures.ThreadPoolExecutor(arguments.jobs) as pool:
        results = list(pool.map(work, rows))
    progress.done()
    os.makedirs(os.path.dirname(arguments.cache), exist_ok=True)
    if arguments.limit:  # a partial run keeps what it did not look at
        fresh = {**cache, **fresh}
    with open(arguments.cache + '.tmp', 'wb') as handle:  # after a full run only its keys: a result of a function that changed or went away is dropped
        pickle.dump(fresh, handle)
    os.replace(arguments.cache + '.tmp', arguments.cache)
    for object_path, _, _ in wholes.values():
        for output in (object_path, us_object(object_path)) if object_path else ():
            if os.path.exists(output):
                os.remove(output)
    pair_of = {address: int(row['other_address'], 16) for address, row in pairs.items()}
    joined = [(us_sites, other_sites) for _, _, _, us_sites, other_sites in results if us_sites is not None and other_sites is not None]
    listed = compare.read_symbol_addresses(scorer.SYMBOLS)  # for a symbol no US site names
    all_bases = {**{site.symbol: address for _, other_sites in joined for site in other_sites if (address := listed.get(site.symbol, listed.get(site.symbol.split('__')[0]))) is not None},
                 **symbol_bases(site for us_sites, _ in joined for site in us_sites)}
    votes, consensus = majority(pair for us_sites, other_sites in joined for pair in data_pairs(us_sites, other_sites))
    _, placed = majority((site.symbol, site.address - site.addend & 0xFFFFFFFF) for _, other_sites in joined for site in other_sites if site.kind != 'local')
    details = []

    os.makedirs(os.path.dirname(arguments.out), exist_ok=True)
    counts, sizes = Counter(), Counter()
    with open(arguments.out, 'w', encoding='utf-8') as handle:
        handle.write('us_address\tname\tother_address\tpair\tscore\taddresses\n')
        for row, pair, score, us_sites, other_sites in results:
            other = pair['other_address'] if pair else ''
            wrong = None  # not known: no score, or code that differs, whose sites say nothing
            if score == 0 and us_sites is not None and other_sites is not None:
                found = wrong_sites(us_sites, other_sites, all_bases, pair_of, consensus, placed)
                details += [(row, site, expected) for site, expected in found]
                wrong = len(found)
            elif score == 0:
                details.append((row, None, None))
            handle.write(f'{row["address"]}\t{row["name"]}\t{other}\t{pair["status"] if pair else "none"}\t{"" if score is None else score}\t'
                         f'{"" if wrong is None else "ok" if not wrong else wrong}\n')
            kind = ('unpaired' if not pair else 'no result' if score is None else 'different' if score > 5 else 'near' if score
                    else 'exact, addresses differ' if wrong or wrong is None else 'exact')
            counts[kind] += 1
            sizes[kind] += int(row['size'])
    with open(os.path.join(os.path.dirname(arguments.out), 'addresses.tsv'), 'w', encoding='utf-8') as handle:
        handle.write('us_address\tother_address\tsites\tagree\n')
        for us_target in sorted(votes):
            handle.write(f'{us_target:#X}\t{consensus[us_target]:#X}\t{sum(votes[us_target].values())}\t{votes[us_target][consensus[us_target]]}\n')
    total, total_size = len(results), sum(sizes.values())
    for kind in ('exact', 'exact, addresses differ', 'near', 'different', 'no result', 'unpaired'):
        print(f'{kind:10} {counts[kind]:5} functions  {sizes[kind]:8} bytes  {100 * sizes[kind] / total_size:5.1f}%')
    print(f'{len(votes)} data addresses mapped; {total} matched US functions checked against {os.path.basename(arguments.other)}')
    for row, site, expected in details:
        print(f'{row["address"]} {row["name"]}: ' + ('its US code is not the US object: sites not checked' if site is None else f'{site.kind} {site.symbol}+{site.addend:#x} is not what the other version holds at {site.address:#x}' if expected is None
                                                   else f'{site.kind} {site.symbol}+{site.addend:#x} is {site.address:#x} there, expected {expected:#x}'))
    return 0


if __name__ == '__main__':
    sys.exit(main())
