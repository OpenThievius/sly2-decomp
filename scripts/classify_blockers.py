#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""classify_blockers.py [--check]: flags the functions that are permanent blockers for C, as sly1-decomp does for its `vu`, `mmi` and
`handwritten` tags, and writes them to config/us/blockers.tsv (address, name, size, kind).

A function is a blocker when its code holds an instruction C has no form for and AGENTS.md does not let us write as inline asm:

  vu           a VU0 macro instruction (`lqc2`, `sqc2`, `qmtc2`, `qmfc2`, `cfc2`, `ctc2`, `vadd`, `vmul`, `vmadd`...)
  mmi          a multimedia instruction (`pextuw`, `pcpyld`, `prot3w`, `ppacw`...)
  system       a COP0 or system instruction (`mfc0`, `mtc0`, `ei`, `di`, `sync`, `eret`, `cache`, `syscall`; not `break`, which the compiler emits for a division by zero)
  handwritten  listed in config/us/handwritten_asm.txt (spimdisasm marks hand-written assembly)
  gp           (inline kind since 2026-11-30: the shared $gp helpers) `$gp` used as an ordinary register (retail never addresses data through `$gp`, so any instruction naming it is
               one): swapped around an indirect call (Sony's ChangeGP idiom) or read as a value and stored. C reaches it only through
               a register pin, which AGENTS.md bans (survey and ruling 2026-11-12, docs/build/vu0-mmi.md). Not final, like `mmi`
  remnant      not a function: nothing in retail reaches it (no `jal`, `j` or branch target, no data word, no `lui`+`addiu`/`ori` pair,
               not the entry point) and it has no control-transfer instruction (no return, jump, branch or call), so no compiled
               function can be it: an epilogue left behind (`addiu $sp,$sp,N; nop`) or one or two leftover instructions. Every
               matched function either is reached or returns (measured 2026-11-09, docs/PRESERVATION_AND_PORT.md)

Such a function stays assembly: it is built from the original assembly, never counted as matched, and left out of the work queues
(list_functions.py, claim.py). Read from the split (`make elf` first); names, addresses and sizes only. With --check it exits 1 when
the committed table is stale. See docs/build/vu0-mmi.md.

Not a blocker, though it holds such an instruction, when it is not hand-written (ruled 2026-12-22, as sly1-decomp does): a function with
the compiler's frame (`addiu $sp,$sp,-N` in its first six instructions and `+N` in its last eight), whatever its share of those
instructions; a frameless VU0 leaf; a frameless function with system instructions only, at most INLINE_SHARE of them. It is compiled C
that needs shared inline-assembly helpers (include/vu0inline.h, ps2inline.h), so it is work to do like any unmatched function;
config/us/inline_functions.tsv lists them (docs/build/inline-asm-helpers.md)."""
import os
import re
import struct
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
TABLE = os.path.join(ROOT, 'config', 'us', 'blockers.tsv')
INLINE_TABLE = os.path.join(ROOT, 'config', 'us', 'inline_functions.tsv')
INLINE_SHARE = 0.10  # frameless system-only functions; framed ones have had no cutoff since 2026-12-22 (docs/build/inline-asm-helpers.md)
HANDWRITTEN = os.path.join(ROOT, 'config', 'us', 'handwritten_asm.txt')
ELF = os.path.join(ROOT, 'work', 'elf', 'SCUS_973.16')
INSTRUCTION = re.compile(r'^\s*/\*[^*]*\*/\s+(\w[\w.]*)')

VU = re.compile(r'^(lqc2|sqc2|qmtc2|qmfc2|cfc2|ctc2|v(?:add|sub|mul|madd|msub|max|mini|opmsub|opmula|div|sqrt|rsqrt|abs|ftoi|itof|clip|mr32|move|nop|ior|iaddi|lqi|sqi|callms|lq|sq)\w*)(?:\.\w+)?$')
MMI = re.compile(r'^(?:p(?:extuw|extlw|cpyld|cpyud|extub|extlb|extuh|extlh|ackw|rot3w|sllw|srlw|raw|addw|subw|maxw|minw|and|xor|nor|mfhl|mthl|addh|subh|sllh|srlh|srah|cgth|maxh|minh|ackb|cpyh|adduw|subb)|qfsrv|mtsab|mtsah)$')  # halfword, byte and funnel-shift forms added 2026-11-12: unmatched code only, never in a matched function
SYSTEM = re.compile(r'^(mfc0|mtc0|ei|di|sync|eret|cache|syscall|tlbr|tlbwi|tlbwr|tlbp)$')  # not `break`: the compiler emits it for a division by zero
GLOBAL_POINTER = re.compile(r'\$gp\b')


def uses_global_pointer(lines):
    """True when one of the function's instructions names `$gp` (an ordinary-register use: retail has no `$gp`-relative accesses)."""
    return any(GLOBAL_POINTER.search(line) for line in lines if INSTRUCTION.match(line))


def kind_of(mnemonics):
    """'vu', 'mmi', 'system' or None for the mnemonics of one function (the first kind found, in that order)."""
    for kind, pattern in (('vu', VU), ('mmi', MMI), ('system', SYSTEM)):
        if any(pattern.match(mnemonic) for mnemonic in mnemonics):
            return kind
    return None


CONTROL_TRANSFER = re.compile(r'^(jr|jalr|j|jal|b\w*|bc[012]\w*|eret|syscall|break)$')
BRANCH_OPCODES = {1, 4, 5, 6, 7, 20, 21, 22, 23}  # REGIMM, beq, bne, blez, bgtz and their likely forms
PAIR_WINDOW = 8  # instructions between a `lui` and the `addiu`/`ori` that completes the address


def transfers_control(mnemonics):
    """True when one of the mnemonics returns, jumps, branches or calls."""
    return any(CONTROL_TRANSFER.match(mnemonic) for mnemonic in mnemonics)


def is_remnant(address, mnemonics, references):
    """True for a leftover that is no function: nothing in retail reaches it and it holds no control transfer. A frameless VU0 leaf returns, so
    this is asked before is_inline (0x11B300, five instructions ending in two stack adjustments, was filed as one)."""
    return address not in references and not transfers_control(mnemonics)


def references_in_words(words, base):
    """Every address the words could aim at: each word itself (a pointer in data), `j`/`jal` targets, branch targets (COP1 and COP2
    branches included) and `lui` + `addiu`/`ori` pairs on the same register within PAIR_WINDOW instructions."""
    found = set()
    pending = {}
    for index, word in enumerate(words):
        pc = base + index * 4
        opcode = word >> 26
        found.add(word)
        if opcode in (2, 3):
            found.add((pc & 0xF0000000) | ((word & 0x3FFFFFF) << 2))
        if opcode in BRANCH_OPCODES or (opcode in (17, 18) and (word >> 21) & 31 == 8):
            offset = word & 0xFFFF
            found.add(pc + 4 + ((offset - 0x10000 if offset & 0x8000 else offset) << 2))
        if opcode == 15:
            pending[(word >> 16) & 31] = ((word & 0xFFFF) << 16, index)
        if opcode in (9, 13):
            source = (word >> 21) & 31
            if source in pending and index - pending[source][1] < PAIR_WINDOW:
                offset = word & 0xFFFF
                if opcode == 9 and offset & 0x8000:
                    offset -= 0x10000
                found.add((pending[source][0] + offset) & 0xFFFFFFFF)
    return found


def referenced_addresses(path=ELF):
    """references_in_words over every loaded segment of the executable, plus its entry point."""
    data = open(path, 'rb').read()
    entry, header_offset = struct.unpack_from('<II', data, 0x18)
    count = struct.unpack_from('<H', data, 0x2C)[0]
    found = {entry}
    for index in range(count):
        kind, offset, address, _, size = struct.unpack_from('<5I', data, header_offset + index * 32)
        if kind == 1 and size:
            found |= references_in_words(struct.unpack_from(f'<{size // 4}I', data, offset), address)
    return found


WORD_COMMENT = re.compile(r'^\s*/\*[^*]*\*/\s+\.word\s+\S+\s*#\s*(\w[\w.]*)')


def mnemonics_of(lines):
    found = []
    for line in lines:
        match = INSTRUCTION.match(line)
        if match:
            found.append(match.group(1))
            continue
        named = WORD_COMMENT.match(line)  # an instruction the disassembler does not know (vsqrt, the 3-operand mult) is a .word with its mnemonic in the comment
        if named:
            found.append(named.group(1))
    return found


FRAME_OPEN = re.compile(r'\baddiu\s+\$sp, \$sp, -0x[0-9A-Fa-f]+\s*$')
FRAME_CLOSE = re.compile(r'\baddiu\s+\$sp, \$sp, 0x[0-9A-Fa-f]+\s*$')


def special_share(mnemonics):
    """The share of a function's instructions that are VU0, MMI or system instructions."""
    special = sum(1 for mnemonic in mnemonics if VU.match(mnemonic) or MMI.match(mnemonic) or SYSTEM.match(mnemonic))
    return special / len(mnemonics) if mnemonics else 0.0


def framed(lines):
    """True when the function opens and closes the compiler's stack frame (first six and last eight instructions)."""
    code = [line for line in lines if INSTRUCTION.match(line)]
    return any(FRAME_OPEN.search(line) for line in code[:6]) and any(FRAME_CLOSE.search(line) for line in code[-8:])


def is_inline(lines, mnemonics):
    """True for compiled C that needs shared helpers (ruled 2026-12-22, sly1-decomp's rule): a function with the compiler's frame, whatever its
    share of VU0, MMI or system instructions; a frameless VU0 leaf (sly1-decomp matched all of its game-code ones as C); or a frameless
    function with system instructions only, at most INLINE_SHARE of them (ruled 2026-11-30). Frameless MMI functions stay blockers."""
    if framed(lines):
        return True
    has_mmi = any(MMI.match(mnemonic) for mnemonic in mnemonics)
    has_system = any(SYSTEM.match(mnemonic) for mnemonic in mnemonics)
    if kind_of(mnemonics) == 'vu':
        return not has_mmi and not has_system
    return kind_of(mnemonics) == 'system' and special_share(mnemonics) <= INLINE_SHARE


def handwritten():
    if not os.path.exists(HANDWRITTEN):
        return set()
    with open(HANDWRITTEN, encoding='utf-8') as listing:
        return {int(line.split()[0], 16) for line in listing if line.strip() and not line.startswith('#')}


# MPEG pixel-output and motion-compensation routines, ruled hand-written (Theo, 2026-12-24): the only functions of retail that count down with
# a trapping `addi`, 0x252548 holds its constant in mid-code, and helper-only C scored 27 to 55 words off (docs/build/vu0-mmi.md).
RULED_HANDWRITTEN = frozenset((0x252458, 0x252548, 0x252788, 0x252800, 0x252898, 0x252950, 0x252A20, 0x252AD0, 0x252B88, 0x252C80,
                               0x252D80, 0x252E20, 0x252ED0, 0x252FB0, 0x253098, 0x253170, 0x253240, 0x253360))


# Startup code (Theo, 2026-12-25): the entry point (syscalls, `$at`) and the bare tail jump to `exit` after it.
RULED_HANDWRITTEN |= frozenset((0x100008, 0x100218))
# The C library's strncpy (Theo, 2026-12-25): its loop branches into the wrong copy loop and one zero test is inverted, also in Sly 1's
# copy, which sly1-decomp records as assembled from a .S source (source:sly1-decomp CopyStringBounded).
RULED_HANDWRITTEN |= frozenset((0x233638,))
# memcmp, memcpy, memmove, memset and strcmp (Theo, 2026-12-25): sly1-decomp records Sly 1's copies, near-identical to these, as members of
# the toolchain's libc.a assembled from a .S source (source:sly1-decomp CompareMemory, CopyBytes, MoveMemory, FillMemory, CompareStrings).
RULED_HANDWRITTEN |= frozenset((0x233178, 0x23320C, 0x2332B8, 0x2333B4, 0x2401D8))
# strncmp (Theo, 2026-12-25): the MMI string loop of the same C library family. func_0023A1D0, the 64-bit system time (ruled the same day,
# delegated): an asm block in a C shell, with an empty return slot, two `lwu` of one address and temporaries no compiled draft takes.
RULED_HANDWRITTEN |= frozenset((0x233470, 0x23A1D0))
# The three matrix routines InvertMatrix3, LoadRotateMatrixSinCos and InvertMatrix4Affine (ruled 2026-12-25, delegated): a compiled C++
# shell around one hand-written VU0 statement, with forms and a register use no per-instruction helper reproduces.
RULED_HANDWRITTEN |= frozenset((0x11B340, 0x11B480, 0x11C318))
# Leftovers of the split that are not functions, which is_remnant misses because they are reached or hold a jump (Theo, 2026-12-25):
# two padding words, a dead chunk after a `jr` that reads an unset register, and an epilogue left behind.
RULED_REMNANTS = frozenset((0x100000, 0x23B21C, 0x259AC8))


def marker_only():
    """Addresses whose only handwritten tag is spimdisasm's `marker` (no $at, syscall, trap, MMI or VU0 evidence): a guess, not proof (ruled 2026-11-30)."""
    if not os.path.exists(HANDWRITTEN):
        return set()
    with open(HANDWRITTEN, encoding='utf-8') as listing:
        return {int(line.split()[0], 16) for line in listing if line.strip() and not line.startswith('#') and line.split()[3:] == ['marker']}


def matched_addresses():
    """Addresses of the functions src/MANIFEST.tsv lists: matched C. One of them is never a blocker, whatever its share (the guard below
    proves each reaches its special instructions through the shared helpers); counting `.word` instructions (vsqrt, the 3-operand mult)
    put two of them just over the 10% cutoff (2026-11-30)."""
    if not os.path.exists(MANIFEST):
        return set()
    with open(MANIFEST, encoding='utf-8') as handle:
        return {int(line.split('\t')[0], 16) for line in list(handle)[1:] if line.strip()}


def split_ruled(units):
    """The units cut at every ruled hand-written address: the assembly is cut on 8-byte boundaries only, so memcpy and memset, which start
    between them, sat inside the function before them and had no row of their own."""
    from asm_units import INSTRUCTION, split_chunk
    result = []
    for unit in units:
        pieces = split_chunk(unit['lines'], RULED_HANDWRITTEN)
        starts = [unit['address']] + [next(int(INSTRUCTION.match(line).group(1), 16) for line in lines if INSTRUCTION.match(line))
                                      for lines in pieces[1:]]
        for index, lines in enumerate(pieces):
            name = unit['name'] if index == 0 else next(line.split()[1] for line in lines if line.strip().startswith('glabel '))
            end = starts[index + 1] if index + 1 < len(pieces) else unit['end']
            result.append(dict(unit, address=starts[index], name=name, lines=lines, end=end))
    return result


def build():
    sys.path.insert(0, os.path.join(ROOT, 'scripts', 'build'))
    from asm_units import read_units
    os.chdir(ROOT)
    _, units = read_units('build/splat')
    units = split_ruled(units)
    hand = handwritten() - marker_only()
    matched = matched_addresses()
    references = referenced_addresses()
    rows, inline = [], []
    for unit in units:
        mnemonics = mnemonics_of(unit['lines'])
        special = kind_of(mnemonics)
        remnant = is_remnant(unit['address'], mnemonics, references)
        if special == 'vu' and remnant and not framed(unit['lines']) and unit['address'] not in hand | matched:
            rows.append((unit['address'], unit['name'], unit['end'] - unit['address'], 'remnant'))
            continue
        if special and unit['address'] not in hand | RULED_HANDWRITTEN and (unit['address'] in matched or is_inline(unit['lines'], mnemonics)):
            inline.append((unit['address'], unit['name'], unit['end'] - unit['address'], special))
            continue
        if not special and unit['address'] not in hand and uses_global_pointer(unit['lines']):  # ChangeGP through the $gp helpers (ruled 2026-11-30)
            inline.append((unit['address'], unit['name'], unit['end'] - unit['address'], 'gp'))
            continue
        kind = 'remnant' if unit['address'] in RULED_REMNANTS else 'handwritten' if unit['address'] in RULED_HANDWRITTEN else (special or ('handwritten' if unit['address'] in hand else None)
                or ('gp' if uses_global_pointer(unit['lines']) else None)
                or ('remnant' if remnant else None))
        if kind:
            rows.append((unit['address'], unit['name'], unit['end'] - unit['address'], kind))
    # 0x23B21C has a label of its own after func_0023B170's `.size` but no unit of its own here, while objdiff counts it apart
    listed = {row[0] for row in rows}
    rows += [(address, f'func_{address:08X}', 8, 'remnant') for address in RULED_REMNANTS if address not in listed]
    return sorted(rows), sorted(inline)


def render(rows):
    lines = ['address\tname\tsize\tkind']
    lines += [f'{address:#X}\t{name}\t{size}\t{kind}' for address, name, size, kind in rows]
    return '\n'.join(lines) + '\n'


def read_table():
    """{address: kind} of the committed table, empty when it does not exist."""
    if not os.path.exists(TABLE):
        return {}
    with open(TABLE, encoding='utf-8') as handle:
        return {int(line.split('\t')[0], 16): line.rstrip('\n').split('\t')[3] for line in list(handle)[1:] if line.strip()}


def names():
    """The function names of the committed table (empty when it does not exist)."""
    found = set()
    if os.path.exists(TABLE):
        with open(TABLE, encoding='utf-8') as handle:
            for line in list(handle)[1:]:
                if line.strip():
                    found.add(line.split('\t')[1])
    return found


# Kinds that are final: the function stays original assembly for good, so the reports leave it out of the count (scripts/blockers_report.py).
# `mmi` is not here: some of those functions may still become C through the shared helpers, so they stay counted as unmatched until a survey rules.
# Nor is `gp`: compiled C that needs a register the rules forbid naming; counted as unmatched until a ruling on a shared form (2026-11-12).
FINAL_KINDS = ('system', 'remnant', 'vu', 'handwritten')


def final_names():
    """{function name: kind} of the committed table's blockers whose kind is final (empty when it does not exist)."""
    found = {}
    if os.path.exists(TABLE):
        with open(TABLE, encoding='utf-8') as handle:
            for line in list(handle)[1:]:
                fields = line.rstrip('\n').split('\t')
                if len(fields) >= 4 and fields[3] in FINAL_KINDS:
                    found[fields[1]] = fields[3]
    return found


HELPER_HEADERS = ('vu0inline.h', 'ps2inline.h', 'vu0class.h')
MANIFEST = os.path.join(ROOT, 'src', 'MANIFEST.tsv')


def unhelped_specials(functions):
    """Guardrail (2026-11-12): [(name, file, kind)] of matched functions that hold an instruction of the VU0, MMI or system lists
    in a source that includes none of the shared helper headers. `functions` is [(name, file, mnemonics, text of the file)].
    Matched C reaches these instructions only through include/vu0inline.h and include/ps2inline.h (AGENTS.md "Matching rules"), so a hit
    means inline asm or a bare instruction outside the helpers, or a regex that lists something the compiler emits by itself
    (`por`, `mult1`, `max.s` and `min.s` occur in 143, 12, 16 and 10 matched functions and are rightly not listed)."""
    return [(name, file, kind_of(mnemonics)) for name, file, mnemonics, text in functions
            if kind_of(mnemonics) and not any(header in text for header in HELPER_HEADERS)]


def guard_matched():
    """Disassemble every matched function of src/MANIFEST.tsv and run unhelped_specials on it; prints the hits. Needs `make elf`."""
    import rabbitizer
    data = open(ELF, 'rb').read()
    header_offset = struct.unpack_from('<I', data, 0x1C)[0]
    segments = []
    for index in range(struct.unpack_from('<H', data, 0x2C)[0]):
        kind, offset, address, _, size = struct.unpack_from('<5I', data, header_offset + index * 32)
        if kind == 1 and size:
            segments.append((address, offset, size))
    functions, texts = [], {}
    with open(MANIFEST, encoding='utf-8') as handle:
        rows = [line.rstrip('\n').split('\t') for line in handle][1:]
    for row in rows:
        address, name, size, file = int(row[0], 16), row[1], int(row[2]), row[3]
        segment = next((s for s in segments if s[0] <= address < s[0] + s[2]), None)
        if segment is None:
            continue
        words = struct.unpack_from(f'<{size // 4}I', data, segment[1] + address - segment[0])
        mnemonics = [rabbitizer.Instruction(word, address + 4 * index, category=rabbitizer.InstrCategory.R5900).getOpcodeName()
                     for index, word in enumerate(words)]
        if file not in texts:
            path = os.path.join(ROOT, 'src', file)
            texts[file] = open(path, encoding='utf-8', errors='replace').read() if os.path.exists(path) else ''
        functions.append((name, file, mnemonics, texts[file]))
    hits = unhelped_specials(functions)
    for name, file, kind in hits:
        print(f'guard: {name} ({file}) holds a {kind} instruction and its source includes no helper header')
    print(f'guard: {len(functions)} matched functions checked, {len(hits)} outside the helpers')
    return 1 if hits else 0


def main():
    if '--guard' in sys.argv:
        return guard_matched()
    blockers, inline = build()
    text, inline_text = render(blockers), render(inline)
    if '--check' in sys.argv:
        current = open(TABLE, encoding='utf-8').read() if os.path.exists(TABLE) else ''
        current_inline = open(INLINE_TABLE, encoding='utf-8').read() if os.path.exists(INLINE_TABLE) else ''
        fresh = current == text and current_inline == inline_text
        print('ok: config/us/blockers.tsv and inline_functions.tsv are current' if fresh else 'stale: run python3 scripts/classify_blockers.py')
        return 0 if fresh else 1
    with open(TABLE, 'w', encoding='utf-8') as handle:
        handle.write(text)
    with open(INLINE_TABLE, 'w', encoding='utf-8') as handle:
        handle.write(inline_text)
    counts = {}
    for line in text.split('\n')[1:]:
        if line:
            kind = line.split('\t')[3]
            counts[kind] = counts.get(kind, 0) + 1
    print(f'{sum(counts.values())} blockers: ' + ', '.join(f'{kind} {count}' for kind, count in sorted(counts.items())))
    print(f'{len(inline)} inline (compiled C needing a shared helper, {sum(row[2] for row in inline)} bytes): config/us/inline_functions.tsv')
    return 0


if __name__ == '__main__':
    sys.exit(main())
