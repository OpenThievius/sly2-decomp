# SPDX-License-Identifier: GPL-3.0-or-later
"""delay_slots.py: the delay-slot placement of the assembler that built Sony's libraries, for the SDK range (config/us/sony_gcc29.txt).

Sony's ee-gcc 2.9-ee-991111 never puts a volatile access into a delay slot: it marks the access with `#.set volatile` / `#.set novolatile`
(comments in its output) and leaves the `jal` after a volatile store in reorder mode with an empty slot. The assembler we have for that
range then adds a `nop`; retail's moved the store into the slot (0x24B480 sceMpegInit: `jal sceIpuInit` with `sw $zero, 0($v1)` in its slot).
This rewrites the compiler's assembly text the way that assembler did: a volatile store that directly precedes a reorder-mode `jal`, return
or conditional branch (`beq`, `bne`, `beqz`, `bnez`, `bgez`, `bgtz`, `blez`, `bltz`; not the branch-likely forms) moves into its slot, under
`.set noreorder`. A store to a symbol or a constant address keeps the assembler's `lui $at` before the
jump and the `sw ...($at)` goes into the slot.

A volatile load moves too, in one case only (ruled 2026-12-24): a load `off($reg)`, one instruction, that directly precedes a reorder-mode
`jal` (0x242840 sceCdRead: `jal SignalSema` with `lw $a0, %lo(D_002C6768)($v0)` in its slot). A load from a bare symbol is an assembler
macro and stays, as does a load before a return or a branch. And no volatile access, store or load, moves when the instruction before it stood
under `.set noreorder`: that is what leaves the slot empty after the compiler's own filled jumps (0x2418D0, 0x241C98, 0x241F98, 0x2423D8,
0x2425F0, 0x242B78). Labels and directives between the two do not lift that.

Applied to the compiler's output of every `sony29` function by scripts/build/compile_unit.py; nothing else uses the text. The rule and its
measurements are in docs/build/assembler.md ("Delay slots of the SDK range"). Written for this repository from the retail words of the
functions it moves; the same idea is in OpenThievius/sly1-decomp's tools/volatile_slots.py and OpenRAC's rac1-decomp (THIRD_PARTY_NOTICES.md).

    python3 scripts/build/delay_slots.py IN.s [OUT.s]    (rewrites IN.s in place without OUT.s)
"""
import re
import sys

STORE = re.compile(r'^\s*(sb|sh|sw|sd)\s+(\$\w+),\s*(\S.*?)\s*$')
LOAD = re.compile(r'^\s*(lb|lbu|lh|lhu|lw|lwu|ld)\s+(\$\w+),\s*(\S.*\(\$\w+\))\s*$')  # one instruction: a load from a bare symbol is an assembler macro
BASED = re.compile(r'^(.*)\((\$\w+)\)$')
JUMP_AND_LINK = re.compile(r'^\s*jal\s+\S+\s*$')
RETURN = re.compile(r'^\s*j\s+\$(31|ra)\s*$')
# A conditional branch, not a branch-likely: the store runs on both paths, as it did before the branch (a store writes no register the branch reads).
CONDITIONAL_BRANCH = re.compile(r'^\s*(beq|bne|beqz|bnez|bgez|bgtz|blez|bltz)\s+\S.*$')
RETURN_ADDRESS = ('$31', '$ra')


def is_instruction(line):
    stripped = line.strip()
    return bool(stripped) and not stripped.startswith(('#', '.')) and not stripped.endswith(':')


def store_with_assembler_pair(operation, register, address, jump):
    """The three lines of a store to a symbol or a constant address around `jump`: the assembler's `lui $at`, the jump, the store through $at.
    A constant's high half carries the sign of its low half (`sw $3, 0x1000b000` is `lui $at, 0x1001` and `sw $3, -20480($at)`)."""
    try:
        value = int(address, 0)
    except ValueError:
        value = None
    if value is None:
        high, low = f'%hi({address})', f'%lo({address})'
    else:
        low = ((value & 0xFFFF) ^ 0x8000) - 0x8000
        high, low = str(((value - low) >> 16) & 0xFFFF), str(low)
    return [f'\tlui\t$1,{high}', jump, f'\t{operation}\t{register},{low}($1)']


def fits_a_slot(operation_line):
    """Whether the volatile access may be moved: it does not use the return address, which the jump overwrites."""
    match = STORE.match(operation_line) or LOAD.match(operation_line)
    based = BASED.match(match.group(3))
    return match.group(2) not in RETURN_ADDRESS and not (based and based.group(2) in RETURN_ADDRESS)


def takes_into_its_slot(jump, operation_line):
    """Whether `jump` takes the volatile access before it: a call takes a store or a load, a return or a conditional branch only a store."""
    if not fits_a_slot(operation_line):
        return False
    if JUMP_AND_LINK.match(jump):
        return True
    return bool(STORE.match(operation_line) and (RETURN.match(jump) or CONDITIONAL_BRANCH.match(jump)))


def fill(assembly):
    """The assembly with each volatile store that directly precedes a reorder-mode `jal`, return or conditional branch, and each volatile load
    `off($reg)` that directly precedes a reorder-mode `jal`, moved into the slot of that jump; none moves after a noreorder instruction."""
    out = []
    reorder = True
    volatile = False
    access = None  # index in `out` of the last volatile store or load, while only comments follow it
    after_noreorder = False  # the instruction before the current one stood under `.set noreorder`: the assembler then does not swap
    for line in assembly.split('\n'):
        stripped = line.strip()
        if stripped.replace(' ', '\t') == '.set\tnoreorder':
            reorder = False
        elif stripped.replace(' ', '\t') == '.set\treorder':
            reorder = True
        if stripped.replace(' ', '\t') == '#.set\tvolatile':
            volatile = True
        elif stripped.replace(' ', '\t') == '#.set\tnovolatile':
            volatile = False
        if reorder and access is not None and takes_into_its_slot(line, out[access]):
            operation, register, address = (STORE.match(out[access]) or LOAD.match(out[access])).groups()
            based = BASED.match(address)
            del out[access]
            out.append('\t.set\tnoreorder')
            out.extend([line, f'\t{operation}\t{register},{address}'] if based else store_with_assembler_pair(operation, register, address, line))
            out.append('\t.set\treorder')
            access = None
            after_noreorder = False
            continue
        if is_instruction(line):
            access = len(out) if (volatile and reorder and not after_noreorder and (STORE.match(line) or LOAD.match(line))) else None
            after_noreorder = not reorder
        elif stripped and not stripped.startswith('#'):
            access = None  # a label or a directive: nothing moves across it
        out.append(line)
    return '\n'.join(out)


def main(arguments=None):
    arguments = sys.argv[1:] if arguments is None else arguments
    source = arguments[0]
    destination = arguments[1] if len(arguments) > 1 else source
    with open(source, encoding='utf-8') as handle:
        text = handle.read()
    with open(destination, 'w', encoding='utf-8') as handle:
        handle.write(fill(text))


if __name__ == '__main__':
    main()
