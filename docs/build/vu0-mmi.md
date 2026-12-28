# VU0 and MMI: permanent blockers

**Superseded in part 2026-12-22:** framed functions of any share and frameless VU0 leaves are now compiled C
([inline-asm-helpers.md](inline-asm-helpers.md) "No cutoff"). The page below is the earlier record.

Sly 2's vector code uses the R5900's VU0 macro mode (`lqc2`, `sqc2`, `qmtc2`, `qmfc2`, `vadd`, `vmul`, `vmadd`...) and its multimedia
instructions (MMI: `pextuw`, `pcpyld`, `prot3w`...). GCC 2.95.3 for the EE has no C form for them. This page records what that costs,
what was tried, and the decision (2026-11-04): these functions are **permanent blockers**, as in sly1-decomp. Rules: [AGENTS.md](../../AGENTS.md); the earlier allowances:
[contributing/exceptions.md](../contributing/exceptions.md). Since 2026-11-11 a function with the compiler's frame whose VU0, MMI and
system instructions are at most 10% of it (5% until 2026-11-12) is not a blocker: it is compiled C matched with the shared helpers of `include/ps2inline.h` and
`include/vu0inline.h`, listed in `config/us/inline_functions.tsv` and counted as to-do ([inline-asm-helpers.md](inline-asm-helpers.md)).
Since 2026-11-30 a frameless function whose special instructions are all system ones, and a function tagged only `marker` as hand-written, are judged
by the same test (see the entries at the end of the decision list).

## The size of it

Measured on the retail disassembly (`build/splat`, 2026-11-04), over the 1,691 functions not matched yet:

| Kind | Functions | Bytes | Share of unmatched bytes |
| :--- | ---: | ---: | ---: |
| VU0 or MMI instruction in the body | 646 | 408,400 | 53% |
| COP0 or system instruction (`mfc0`, `ei`, `sync`, `eret`) | 9 | 1,420 | under 1% |
| Plain code | 1,012 | 354,000 | 46% |

By size the VU/MMI functions are 305 small (up to 400 bytes), 246 medium and 95 large. If every plain function matched and no VU/MMI
function did, matched code would stop at about 70% of the code bytes.

## Why C cannot reach them

- **No C form.** The compiler has no VU0 arithmetic (its MMI builtins are not used: see below). Retail's code contains the instructions, so the original source
  had them in some form, most likely inline asm in macros.
- **Lane moves.** Moving one lane of a 128-bit value to an FP register (`mtc1`/`mfc1` after `lq`) has no C expression either.
- **Scheduling around the asm.** In retail the moves between general registers and VU registers sit in branch delay slots and between
  other instructions. Inline asm blocks keep GCC from scheduling like that, and the saves and frame layout around them differ.
- **Delay slots.** A VU0 instruction in a branch or `jal` delay slot is something an assembler in `.set reorder` mode decides, not the
  compiler. `ps2eeas` would not put a COP2 instruction there (it padded with `nop`s); a plain GNU `as` did, but lacked the hazard `nop`s and loop padding. Not measured for `bin/ee-as.exe`.

## What was tried here (2026-10 to 2026-11-03)

About 540 matched sources used inline asm for these instructions before the rule changed. The constructs, with the evidence for each, are
in [contributing/exceptions.md](../contributing/exceptions.md) ("History: inline asm in sources, before 2026-11-04"):

- inline `asm` blocks with `"r"`, `"m"` and `"=m"` operands, and fence tokens to order blocks;
- `"j"` operands (the compiler's VU register class) on `QW` variables, compiled with `-mvu0-use-vf0-15`
  (`config/us/vu0_regs.txt`): the compiler allocates the `vf` registers and emits the `lqc2`/`sqc2`/`qmtc2`/`qmfc2` moves itself, which
  reproduced retail's delay-slot moves in about 25 functions that no plain asm block reached;
- a pass that moved a VU0 instruction into the delay slot of the branch after it, because `ps2eeas` would not.

All of it is gone since 2026-11-04: 236 matched functions with inline asm (62,632 bytes) and 11 with `volatile` on plain data went back
to assembly.

## The decision: permanent blockers (2026-11-04)

As in sly1-decomp, whose function list tags `vu`, `mmi` and `handwritten` functions as blockers ("permanent for C: no inline asm") and counts
original assembly as finished apart from the exact C:

- `scripts/classify_blockers.py` (`make blockers`, after `make elf`) writes `config/us/blockers.tsv` (address, name, size, kind) from the
  disassembly: `vu` (a VU0 macro instruction), `mmi` (a multimedia instruction), `system` (COP0 or a system instruction: `mfc0`, `ei`, `sync`,
  not `break`, which the compiler emits for a division by zero) and `handwritten` (`config/us/handwritten_asm.txt`). 853 functions on
  2026-11-04.
- Since 2026-11-09 a fifth kind, `remnant`: a chunk of the split that is not a function. Nothing in retail reaches it (no `jal`, `j` or
  branch target, no data word, no `lui`+`addiu`/`ori` pair, not the entry point) and it has no control-transfer instruction, so no
  compiled function can be it: an epilogue left behind (`addiu $sp,$sp,N; nop`) or one or two leftover instructions. 162 chunks, 2,640
  bytes. The control: every one of the 5,333 matched functions is reached or returns (9 are unreached but return), and the same reference
  check reaches 5,325 of them. sly1-decomp's audit of 2026-11-07 calls the same thing remnants. 1,015 blockers in all.
- A blocker stays **assembly**: it is built from the original assembly and is never matched in C. No inline asm, no exception.
- It is **left out of the work queues**: `list_functions.py` skips it (`--blockers` shows it, `--status blocked` lists only them) and
  `claim.py init` skips it. `work/report.json` gives it the status `blocked`.
- Since 2026-11-12 the **final** kinds (`system`, `remnant`, `vu`, `handwritten`) are **left out of the count**: they are neither matched nor
  unmatched. `make objdiff` runs `scripts/blockers_report.py`, which removes them from `progress/us/report.json` and recomputes the code,
  function, unit and category measures; `pal_report.py` builds from that report, so PAL leaves them out too. The README table shows the
  matched share of what C can express, and how many functions and bytes are left out (`progress/us/blockers.json`). Before that date they
  counted as finished and the README showed an "exact C" share apart (24.4% of the code, 941 functions).
- Since 2026-12-24 (ruled by Theo) frameless MMI functions may be attempted with the shared helpers; five game-code leaves match. The 18 MPEG
  pixel-output and motion-compensation routines (0x252458-0x253360) are `handwritten` (`RULED_HANDWRITTEN` in `scripts/classify_blockers.py`):
  they alone count down with a trapping `addi`, 0x252548 holds its constant in mid-code, and helper-only C scored 27 to 55 words off.
  Retail's `cc1plus` 1.36 does accept MMI builtins (`__builtin_pand`, `__builtin_pcpyud`...); no matched source uses one and no ruling allows it yet.
- Since 2026-12-25 (ruled by Theo) five more are left out of the count: the entry point 0x100008 and the tail jump 0x100218 as `handwritten`, and
  0x100000 (padding), 0x23B21C (an epilogue) and 0x259AC8 (a dead chunk) as `remnant`. None of them was matched; the total drops by five.
- The `mmi` kind is **not final yet**: some of those functions may become C through the shared helpers (`include/ps2inline.h`), so they stay
  in the totals as unmatched until a survey rules.
- Since 2026-11-12 a sixth kind, `gp`, also **not final**: an instruction names `$gp`. Retail never addresses data through `$gp`, so every
  such use is an ordinary-register one: Sony's ChangeGP idiom, `$gp` swapped to a callee's value around an indirect call and restored (8
  functions), or `$gp` read as a value and stored in a callback or RPC record (5). 13 functions, 3,760 bytes, all in the SDK range; six
  more that touch `$gp` keep a final kind (`system`, `handwritten`). No matched function reads or writes `$gp`, and the only C form found
  is a register pin (`register void *g asm("$28")`, score 4 on 0x241BB8, and GCC then schedules the `$gp` load after the call), which
  AGENTS.md bans. They are left out of the work queues and counted as unmatched until a ruling on one shared form or on making the kind
  final. Survey: one line of semantics each in `config/matching/function_status.tsv`.
- Since 2026-11-30 a function whose special instructions are all **system** ones (`sync`, `ei`...) at most 10% of it is not a blocker even
  without the compiler's stack frame (a leaf has none): compiled C that needs the shared helpers. Two functions changed,
  `sceGsSetDefClear` and `CbWrite__15CQueueOutputIpuiPv`, one `sync` each. Frameless VU0 and MMI functions are unchanged (seven would
  flip; no ruling covers them), and the syscall stubs and hand-written routines stay blockers.
- Since 2026-11-30 a function whose only hand-written tag is spimdisasm's `marker` (`config/us/handwritten_asm.txt`) is classified by its
  instructions like any other: framed or system-only, with at most 10% special instructions and no `$gp` swap, it is inline kind. 12 functions moved (the
  libkernel Intc and Dmac wrappers, `TickReadCount`, `VBlankS_Interrupt__Fi`, `ResetGs__Fv`...). Functions tagged `at`, `syscall`, `trap`,
  `mmi` or `vu0` stay hand-written blockers: syscall stubs are libkernel assembly.
- Since 2026-11-30 the `gp` kind is **final no more**: a function that uses `$gp` as an ordinary register (Sony's ChangeGP) is inline kind, written
  with the `$gp` helpers of `include/ps2inline.h` (`SwapGlobalPointer`, `ReadGlobalPointer`, `WriteGlobalPointer`). 15 functions moved, 13 of kind
  `gp` and the two `$gp` functions of kind `system` (`HandleSifDmaInterrupt`, `HandleTimerInterrupt`); `func_00237B90` and `func_00242E48` (more than 10% special) stayed until the cutoff was
  dropped on 2026-12-22 (both matched since, with Sony's gcc).
- 2026-11-30, a classifier fix, not a new rule: the helper-covered test of 2026-11-29 could never match `SqrtX` (`vsqrt; vwaitq; vaddq.x`) or
  `ScaleByReciprocalX` (`vdiv; vwaitq; vmulq.xyzw`). Retail's splat writes `vsqrt` as a `.word` with its mnemonic in a comment, which the stream
  skipped, and the stream drops `vwaitq` while the helper sequences kept it. `mnemonics_of` now reads those `.word` lines (the 3-operand `mult`
  too) and `helper_arithmetic` compares the sequences as the stream sees them. 79 VU0 functions (framed, at most 200 instructions, every
  arithmetic instruction inside a helper sequence) are inline kind now: vu blockers 272 -> 193, blockers 636 -> 557, inline 395 -> 474. No other
  kind moved. Counting the `.word` instructions put two matched functions (`GoalPartnerAttackSly_Update`, `UpdateSeqnodeVjoy`) just over the 10% cutoff, so a
  function listed in src/MANIFEST.tsv is never a blocker (`matched_addresses`).
- A function leaves the list only if its instructions change: the table is content-based, regenerated from the split.

The other options (a narrow written asm exception like `Sqrt`, a compiler with VU0 builtins, plain-math rewrites for the port) are not
taken. Two facts are still unchecked: whether any toolchain build has VU0 builtins, and what `bin/ee-as.exe` does with a COP2 instruction
in a delay slot.

The matched percent is the one to quote for matching progress: it counts only C that rebuilds retail's bytes, over the code C can express.
