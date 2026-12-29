# Hints for the walls

Written 2026-11-20 after wave Z29. The walls it counts are gone (every counted US function matched by 2026-12-25); kept for the levers
and measurements, which still help on a `// steered:` match. These are **hypotheses to test, not findings**: a lever becomes a finding only when it takes a function of
the class to 0 against a control (`config/matching/function_status.tsv`, `unlock` column; AGENTS.md "Never attempt a walled function"). Use this page to
pick what to try first when a wave on walls is unlocked; `claim.py init --unlock '<finding>'` queues them.

## Tie walls (155)

Levers that took a near miss to 0 or closer in waves Z23 to Z29 (details in levers.md, "More fixes from 2026-11-20"):

- **`T *const` on a spilled pointer parameter.** The const marks the spill slot as unchanging, so sched2 no longer orders its reload after stores
  through another pointer (`LoadMovieCharacter`, 17 to 5, found with the sched2 dump). Try on scheduling ties where a reload or load sits on the
  wrong side of a store: `scePadPortOpen`, `UpdateGuardSensor`, `func_0023AAF0`.
- **A loop in a `do { } while (0)` statement macro.** A real loop level (allocator weights) and a loop note (scheduling barrier in GCC 2.95).
  Try where a store, `li` or address computation lands one slot early or late next to a loop (`_RunCtorList`, `BuildFixedLightPacket`). Only where the
  original plausibly had the macro.
- **A local, a parameter order or a shared counter that changes allocator priority or hash order.** GCSE PRE creates registers in hash-bucket
  order and the hash of `ibatch+1` depends on the counter's register; an inline's first parameter decides which global is hoisted first
  (`LoadMovieCharacter`, `BuildFixedLightPacket`). Try where the note says two registers swap at the same live length or priority.
- **A `goto` to a label instead of `break`** keeps the loop-head test, so the loop gets its `.p2align` nop (`UpdateAsegaIeaCur`). Try on backward
  searches that are one nop or one compare off. `!(a <= b)` folds to `c.lt.s` under `-ffast-math`: write the positive `<=` that exits the loop.
- **A typed local for a literal threshold.** GCC 2.95 folds a literal into `sltiu`; retail's `sltu v0, 0xFE, alpha` means a variable
  (`FillScreenRect`, exceptions.md). Only where retail shows the register compare.
- **A constant with life 1 in a long loop** is rejected by loop.c ("savings 1 not desirable"); it moves a constant of life 2 or more.
  `-fmove-all-movables` fixes it but only as a file's flag, and breaks other loops in `LoadMovieCharacter`.
- **An early `return` before an endless `for (;;)`** (2026-12-10, `PcgtPointInCbspQuick` 0x118FB0, 19 to 0). `if (!p) return 0; for (;;) { ... }`
  in place of `while (p) { ... }`: the loop is then entered from two places, loop.c prints "Loop at N ignored due to multiple entry points" (`-dL`)
  and moves nothing out of it, so a constant retail rebuilds on every pass (`lui`/`ori`/`mtc1` inside the loop) is no longer hoisted into a
  saved register. The same function needed its child test as one inline (`PcbspClip`, retail's `daddu $v0,$v1` is its return) in both arms.
  One function, no control yet (`config/matching/levers.tsv`, `early-return-endless-loop`, measured `no`): try it where the wall row says a
  loop constant is hoisted that retail rebuilds in the loop.
- **A temp above the first free argument register means lower argument registers are live into a call** (2026-12-10,
  `GetActadjPositionGoal` 0x12D9D0, 3 to 0). Retail held the act pointer in `$a3` while ours took `$a1`: `$a1` and `$a2` were still live
  into the call, so retail's callee takes more arguments than the draft gave it. Check the callee's argument list in retail (its other callers,
  its matched occupant), then forward the caller's own arguments through a call typed with the real signature: the draft called the act's
  vtable slot 5 with the act alone; typed as `(void *, QW *ppos, QW *pvel)` (`ACTVT::slot5`, `GetActPositionGoalVirtual` in `include/act.h`)
  and passed `ppos` and `pvel` through, it scores 0. Control: `PlayMurrayEffectB` (matched) stays 0, and 4 with its pass-through removed. The same
  reading applies to any hand-ordered or wrong prototype. Scan of 156 tie rows on 2026-12-10: 5 of class A (a call whose argument registers
  disagree), only 0x12D9D0 reached 0; partials `InsertPathzoneEndpoints` 0x1C1A38 25 to 12 (real `memmove` signature), `EvaluateAcsb`
  0x138660 49 to 51 (call regions now match, see its row), 0x122CE0 (a signature fix) and 0x17D608. One function, one control
  (`config/matching/levers.tsv`, `pass-through-arguments`).
- **Scaled index first in an address sum** (levers.md, "Scaled index first", 2026-11-16) took `InsertPathzoneEndpoints` 0x1C1A38 from 12 to 0
  on 2026-12-10, the second function after `AddSpawnerOffset`. The scan of 156 tie rows that day found no other row it unlocks: class A empty;
  partials `OriginateParticles` 0x15B7E8 25 to 24, `EvaluateAcsb` 0x138660 49 to 48, `func_0022A220` 113 to 111; GCC canonicalises the
  operand order of `and`/`or`, so those forms do nothing.
- **Measured 2026-12-10, no lever** (rows in `function_status.tsv`): `DrawRhythmHud` 0x152C58 is a full sched2 tie that sched1 decided (the
  weight-0 moves take cycle 1); `EvaluateAcsb` 0x138660 is several gaps, not a `$s2`/`$s3` tie (best 50): among them retail loads a word through
  its own address register before `qmtc2` (`lw $s3,0($s3); qmtc2.ni $s3`), a pattern at 14 sites in 13 retail functions, none matched; our
  `VectorFromWord` path cannot give it (the asm input is a block-local pseudo). Unlock for that class: a helper shape plus a ruling, measured on two of them.
- **A float loaded before `qmtc2.ni` (`lw rX,off(rY); qmtc2.ni rX`, base live or dying)** (2026-12-10, ruled; widened 2026-12-18 with `SetStepGravityRatio`; two functions to 0: `GetJtPipeCpdefi` 3 to 0,
  `ApplyAnimrefMotion` 2 to 0). Retail's `lw rX,off(rX); qmtc2.ni rX` is a reload load: `VectorHolderFromMemory(obj->field)` (include/vu0inline.h,
  a by-reference input with the constraint `"rV"`) reproduces it where `VectorHolderFromWord(*(u32 *)&x)` takes a fresh `$v0`; the plain
  `VectorFromWord` form is not enough at a `$v0` site either (at 0x224380 it gives `lw $v1`). Fold an existing scale local into the
  `VectorHolder` rather than adding a second holder (0x209618: frame 0x70 against 0x60). Elsewhere: `0x20B868` 5 to 2 (a delay-slot tie
  left), `0x190C58` 12 to 10, `0x224380` 2 to 5 (site fixed, three scheduling words appear), `0x20CB28` 19 to 20, `0x138970` 39, `0x138660`
  50 (`$s2` against retail's `$s3`); 0x1A7E60 matches the site in plain code; 0x14E6D0 and 0x20C7E0 are raw-asm drafts; 0x185E40 and
  0x1A0720 are permanent blockers (`config/matching/levers.tsv`, `qmtc2-from-memory`, measured `yes`).
- **Alias class of a holder store** (2026-12-11, one function, no control: `config/matching/levers.tsv`, `alias-class-reference-load`). After
  `VectorHolderFromMemory` a holder store at a fixed address and a struct-member `lqc2` count as non-aliasing and sched1 sinks the store
  (`HandleGadgetObjXps` 0x224380, 5 to 0): read the member through a `const QW &`.
- **A vector result written through a pointer** (`normalize-through-pointer`, measured `yes` on 0x190C58 and 0x20CB28). Retail's `bc1t +6` /
  `qmtc2 rX` delay-slot idiom is a compiler move, not an asm: write the result through a pointer in each branch of an inline. About 57 sites
  in retail, 12 with `bc1t`; all but 0x1CBBA8 are permanent blockers. Also: one call with the arguments assigned in each arm, not two calls.
- **Diagnose before each run**: `sched1.py`, `globalalloc.py`, `regalloc.py` and the `-dL`/`-dG` dumps say which of priority, alias set or
  hoisting decides. Reordering statements is not a lever.

## "Exhausted" walls (90)

The run history labels these (`history.py`: 100 runs over 3 arms, 75 since the last progress), which is unreliable: `UpdateAsegaIeaCur` (289 logged runs) and `FillScreenRect` (183) matched
once a structural change was found with the dumps. Re-triage them with the list above: one worker per function, a bound of 6 to 12 runs, no
off-log compiles, the ones at score 30 or lower first. A new reading of retail's block structure (a type, a field, an inline, a callee
signature) is the unlock the walls name.

## Toolchain walls (12)

- `-fno-gcse` (`GetXfLocalRateMatrix`): the whole-file `-fmove-all-movables` mechanism (`make_whole_files.py`, exceptions.md) is the model for a
  whole-file `-fno-gcse` flag. Needs a ruling and a measured control (precedent `0x13AC18`).
- Delay-slot fill (`func_0024C670`, `GetIpuBits`): needs an assembler or compiler change measured on two functions
  (docs/build/assembler.md). A large job; do not start it for one function.

## Helper walls

A shared helper in `include/ps2inline.h` or `vu0inline.h` needs two measured users. `RefOpMult` reads a float straight into a QW register with
one `lw` (no allowed helper does): survey the other unmatched functions for the same `lw` into a quadword before proposing a helper.

## Hand-written assembly (`memset`, `memcpy`)

Nothing to try. Open decision: a manual-override file next to `handwritten_asm.txt` for functions the detector misses.
