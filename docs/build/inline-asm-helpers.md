# Blockers that are compiled C: what sly1-decomp found and what it means here

Written 2026-11-08; pilot 2026-11-11 (below). Status: **adopted 2026-11-11** (maintainer): the inline kind at the 5% cutoff (10% since 2026-11-12, see "Cutoff raised to 10%"), counted as
to-do; shared one-instruction helpers (widened 2026-12-22, last section) in `include/ps2inline.h` and `include/vu0inline.h`; no `"memory"` clobber; `volatile` only on the
barriers (`sync`, `ei`). The rest of this page records the issue, how the two projects differ, and the pilot.

## The issue

[vu0-mmi.md](vu0-mmi.md) classifies a function as a permanent blocker when its code holds one VU0, MMI or COP0 instruction
(`scripts/classify_blockers.py`). It never looks at the rest of the function. A blocker stays original assembly, counts as finished
apart from the exact C, and is left out of the work queues. But a function can hold a single `lqc2` and otherwise be exactly what GCC
makes of C: its stack frame, saved registers, calls with filled delay slots. For such a function the label "original assembly"
is wrong, and the reported progress hides work that may be possible.

## What sly1-decomp did (public history, 2026-11-07)

- `623ebf38` audited the 890 functions its `original_asm.tsv` listed. Most were compiled C: the VU0, MMI, system or `max.s`/`min.s`
  instruction was 1 to 5% of the function, and the same short sequences recurred across hundreds of functions. It added a third kind,
  **inline**, for a function with the compiler's frame (or holding `max.s`/`min.s`): 579 functions, 366,176 bytes. 169 stayed
  hand-written and 142 were remnants. They still counted as finished.
- `532148ad`, 15 minutes later, stopped counting them as finished and allowed shared inline-assembly helpers: small functions in
  headers of `include/`, for instructions the compiler cannot emit and that recur across retail's functions, never one function's own
  code (`Fpu::Max` and `Fpu::Min` beside `Fpu::Sqrt`). Their README now shows "C with inline assembly to match" as its own figure.
- Effect on its headline: US 4,728 of 4,807 functions (92.93%) to 4,150 (60.01%). Nothing was unmatched. Exact C stayed at 3,838 to
  3,839 and the build still printed MATCH. It is a change of what counts, not a loss of code. The project has matched about 200 of
  them since (4,358, 65.78% on 2026-11-08).

## How the two projects differ

| | sly1-decomp (now) | sly2-decomp (now) |
| :--- | :--- | :--- |
| Inline asm in matched C | allowed as shared helpers in `include/` | not allowed; `Sqrt` is the one exception |
| VU0, MMI, COP0 function | **inline** (to match) when framed and mostly C; otherwise hand-written | permanent blocker, any share of special instructions |
| Counts as finished | hand-written only | all 853 blockers |
| Special instructions are mostly... | short sequences (1 to 5%) | vector code, long VU0 runs |

This project already went the other way once: on 2026-11-04 (`a82e9edc`) the 236 matches with inline asm went back to assembly
(5,304 to 4,836 of 6,757). Sly 1 then moved from "assembly is finished" to "assembly with helpers is work", the reverse step.

## Audit of our 853 blockers (2026-11-08, read-only)

Method: disassemble each blocker from `work/elf/SCUS_973.16`; a candidate has a GCC frame (`addiu $sp,$sp,-N` in the first six
instructions, `+N` in the last eight) and a small share of special instructions (VU0, MMI, COP0, `max.s`, `min.s`). A heuristic, not
proof: it does not check that the rest is real compiler output.

| Share of special instructions (framed functions) | Functions | Bytes |
| :--- | ---: | ---: |
| 2% or less | 31 | 35,208 |
| 5% or less (sly1's top cutoff) | 106 | 99,688 |
| 10% or less | 258 | 195,888 |
| 25% or less | 487 | 342,864 |

- 620 of the 853 are framed; 233 are frameless (16,584 bytes) and stay hand-written.
- The 106 at 5% or less: 72 VU0, 24 MMI, 10 system.
- Sly 1 reclassified 65% of its list. Ours is 12% at 5% and 30% at 10%, because Sly 2's VU0 code is vector-heavy (vectors by value in
  128-bit registers): 354 of 589 VU0 blockers are framed but over 10% special.
- Headline cost if these stop counting as finished: about 106 functions, 1.7 points of the 6,078 (77.41%), at 5%; about 4.2 points at 10%.

## Pros and cons

Keeping today's rule (no inline asm, blockers finished):

- Pro: plain C++ only; no headline drop; a simple rule; the blockers stay out of the queues; cheapest route to the 80% target.
- Con: about 106 to 258 functions are probably C that is labelled assembly; the report overstates what is finished; those functions
  stay opaque; our counts stop being comparable with sly1's.

Adopting sly1's rule (shared helpers, an inline kind that is to-do):

- Pro: honest split between hand-written and C with a few instructions; readable matched source; the same convention as sly1 and as
  `sqrt.s`; new functions to match.
- Con: contradicts AGENTS.md and vu0-mmi.md, so it needs the maintainers' approval and edits to public docs; the cutoff is fuzzy; each
  of the 72 VU0 and 24 MMI functions needs a shared helper that reproduces retail's bytes (nothing is proven until a compile scores 0);
  a looser rule invites more inline asm (258 to 487 functions at 10% to 25%); and it is harder to take back once public.

## What we need to do

A step we will need to take. Order:

1. **Pilot.** Compile-test about 10 of the 106 (2% or less first) with a small shared helper. Decision rule: if most reach score 0,
   the heuristic holds; if not, keep today's rule and drop this page's plan.
2. **Rule change.** If the pilot holds: edit AGENTS.md ("Matching rules", "Permanent blockers") and vu0-mmi.md to allow shared
   inline-asm helpers in `include/` for instructions the compiler cannot emit and that recur across functions; never one function's own
   code. Update `docs/contributing/exceptions.md` and the `record.py` inline-asm scan to allow only those helpers. Maintainer decision.
3. **Classify.** Add an **inline** kind to `scripts/classify_blockers.py` and `config/us/blockers.tsv`, measured by the frame and
   share test above, not by instruction alone. Keep the cutoff in one place and note its source.
4. **Count.** Report inline functions as their own line ("C with inline assembly to match"), not as finished, in the README table,
   `progress/` and `scripts/readme_progress.py`. Expect the headline to fall by up to about 106 functions and say so in the commit body.
5. **Match.** Write the shared helpers (VU0 and MMI headers), then match the inline functions through the normal queue.
6. **PAL.** Run `make pal` after each batch; commit `config/eu/` and `progress/eu/report.json`.

Until step 2 is done, no function may use inline asm, and the memory note about lane-move asm being provisional still applies.

## Pilot (2026-11-11, step 1)

Ten framed blockers at 2% or less special instructions, about 12 compiles each by one worker per two functions (scratch only;
nothing landed). Helpers were `static inline` wrappers of the instruction the compiler cannot emit, generic and reusable, no
register pins. Plain C gives none of these instructions: a vector returned by value as a struct comes back through memory, a
128-bit shift is "unsupported wide integer operation", and a union goes through the stack.

| Function | Special | Before | Pilot | What is left |
| :--- | :--- | ---: | ---: | :--- |
| `func_001430C8` | `prot3w` | (none) | **0** | |
| `StartMotionDma` (SDK) | `sync` | (none) | 0 instructions, 2 link words | a data symbol (`D_451E80`) missing from `symbol_addrs.txt`; needs the Sony compiler (not in `sony_gcc29.txt`) |
| `UpdateRootSprite` | `prot3w` | 2 | 2 | one scheduling swap; the `prot3w` sits right only with a `"memory"` clobber (4 without) |
| `UpdateGuardDamage` | `pextuw` | 75 | 2 | two instructions in the wrong order (the combined lane helper keeps `pextuw` and `mtc1` together) |
| `FJtLandsWithin` | `pextuw` | 33 | 7 | FP register choice of a constant and the lane |
| `Mount_Update` | `pextlw`, `pcpyld` | 59 | 23 | scheduling, two `mfc1` the compiler merges |
| `FSnapPosToPathzone` | `pextuw` | (none) | 28 | loop shape, register allocation |
| `UpdateJtWater` | `pextuw` | 51 | 33 | loop-invariant registers, one extra move |
| `bevy_physics_motor_2048c8` | `pextuw` | 72 | 57 | register allocation, loop strength reduction |
| `PredictAsegEffect` | `lqc2`, `vadd`, `sqc2` | 132 | 80 | frame size (two spilled addresses), register allocation |

Findings:

- In all ten, the helpers reproduce retail's special instructions exactly, in place. Every remaining difference is the compiler's
  own register allocation and scheduling, the same kind of work as the open near misses. The audit's premise (these are compiled C)
  holds for all ten.
- They are not cheap: 1 of 10 at 0 (2 counting the SDK one, whose instructions all match). The plan's decision rule ("if most reach
  score 0") is not met at this effort.
- One instruction per helper works better than a pair: `LaneX` (`mtc1`) and `RotateWords3` (`prot3w`) as separate helpers let
  the scheduler interleave and gave the match; a combined `prot3w`+`mtc1` or `pextuw`+`mtc1` helper fixes their order.
- Helpers used: `LaneZ` (`pextuw`+`mtc1`), `LaneX` (`mtc1`), `RotateWords3` (`prot3w`), `InterleaveLowWords` (`pextlw`),
  `JoinLowDoublewords` (`pcpyld`), `VectorAdd` (`vadd.xyzw`, `"j"` operands, the VU0 flag), `MemoryBarrier` (`sync`, volatile).
- Rulings a rule change would need: whether a `"memory"` clobber on a non-`sync` helper is allowed (it acts as a barrier); whether
  `sync`/`ei` helpers may be volatile.
- Side findings: `po.h` slot 76 (`FInvulnerable`) takes an `int` argument retail passes; `StartMotionDma` belongs on the Sony compiler list.

## Matching waves (2026-11-11)

- MMI functions (wave 1): 4 matched with include/ps2inline.h; `FloatFromWord` added (a lone `mtc1`), so `pextuw` and `mtc1` can sit
  apart as retail places them.
- VU0 functions up to 1,000 bytes (wave 2): 8 matched; `VectorSub` and `SquaredLength` (the ACC chain) moved from the drafts into
  include/vu0inline.h. A function using the VU0 helpers is listed in config/us/vu0_regs.txt; inside a whole file the flag becomes the
  file's (its start is listed) when the whole file proves with it (`make_whole_files.py --land`). Two VU0 matches wait on their whole
  file's merge (`GoalPostWatch_Update` in a C file that cannot include the C++ class headers; `GetSeqnodeObjectPosRad`, a callee declared with
  another argument type).
- Lane helpers whose float stays in a general register (`LaneZInGeneralRegister`: `pextuw` only; `LaneYInGeneralRegister`:
  `prot3w` only): GCC then emits the `mtc1` itself and schedules it by its latency, which settled the near misses that stopped on
  where an asm `mtc1` sat (FJtLandsWithin 2 -> 0, UpdateStreamAmbPositional 6 -> 0, SetHbskHbsks 2 -> 0).
- Candidates still in drafts (each reproduced retail in one function or in near misses only): `SquaredLengthXy`, `SqrtX`,
  `VectorScaleX`, `QuadFromFloat`, `ScaleAddX`, `TransformByRows`, `DotProduct`, `VectorFromWord`.

## Follow-up after wave A1 (2026-11-12)

- Added to include/vu0inline.h, each measured on two functions: `TransformPoint` (vmulax/vmadday/vmaddaz/vmaddw.xyz with vf0w: point
  times a 4x4 matrix, w = 1), `ScaleAddX` (`vadda ACC, vf0, a` + `vmaddx`: a + b * s.x), `VectorFromWord` (`qmtc2` from a word loaded
  with `lw`), `VectorMultiplyXy` (`vmul.xy`), `SumXyInX` (`vaddy.x`). `SquaredLength` takes its input as input only (it was `"+j"`), so
  a caller can reuse the vector; its two matched users still score 0.
- **Accumulator chains.** ACC and Q have no C form and cannot be asm operands, so an instruction that writes ACC (`vmula`, `vadda`,
  `vmadda`) stays in one helper with the instruction that reads ACC into a VU0 register, as `SquaredLength` and `SqrtX` already did. No
  ACC value crosses a helper boundary. This is how "one such instruction each" reads for a chain.
- **Ruling (Theo, 2026-11-12): `SquaredLengthXy`, a pair without ACC or Q, is allowed as one helper.** `vmul.xy` then `vaddy.x` (x*x +
  y*y in lane x) are adjacent in all four retail users (FSeqnodeRecordDone, GoalGoto_Replan, UpdateGuardSpawner, AdjustSlyNewXp); as two
  helpers GCC schedules a load between them (AdjustSlyNewXp scores 7 split, 0 with the pair). The ground for a pair is the same as for a
  chain: retail always has the instructions together, and splitting them is what moves the bytes. A new pair needs the same evidence
  (adjacent in every retail user, measured on more than one function).
- **Ruling (Theo, 2026-11-15): `VectorFromFloats3`, a five-instruction block, is allowed as one helper.** `mfc1` x3, `pextlw`, `pcpyld` build lanes x, y, z of a quadword from three floats. Retail writes the result into the low operand's register and keeps the block adjacent in about 40 functions (SetVectorCylind, SetVectorSphere, GetXfDofValue, GetPerpendicularVector, DecomposeRotateMatrixEuler, ...); split into `InterleaveLowWords` plus `JoinLowDoublewords` the scheduler puts an epilogue `lwc1` between them (SetVectorCylind 2, SetVectorSphere 11 split; 0 with the block). Measured on three drafts; the three matched ps2inline.h users still score 0. Same ground as `SquaredLengthXy`.
- Not added, one user each so far: `VectorDivideX` (`vdiv Q, vf0w, s.x`; `vwaitq`; `vmulq`), `ScaleAddScaleX` (`vmulax` + `vmaddx`),
  `vmax`/`vmini` clamps. `vcallms` + `vmove` (RenderGlobsetTree) is not a helper candidate: the microprogram reads fixed VU registers
  (vf10-vf17), which needs register pins. Ruled 2026-11-15: a named exception for this function only (AGENTS.md), not a helper.

## The VU0 flag follows the include (2026-11-13)

`compile_unit.compile_object` compiles any source that includes `vu0inline.h` with `-mvu0-use-vf0-15`, because its helpers' `"j"` operands
are rejected without it ("Invalid `asm' statement"). So `claim.py verify`, `adopt.py`, `record.py` and `try.py` judge a helper user right
without `TRY_VU0=1` and without a `config/us/vu0_regs.txt` line: before, `claim.py verify` reported `MISMATCH ... fresh None` for every VU0
source (wave I11S and I11O), and `record.py` judged a function in a whole file as "0 new matches" until both the function and the file's
start were listed. Measured: `SetJtPipeState` scores 0 in `try.py` with both lines removed. A judged result cached before the rule (a compile
error) is not reused: the cache key carries the flag. The existing lines stay; the whole-file build path was not re-tested without them.

## The flag per function (2026-11-13)

`-mvu0-use-vf0-15` is not only for helper users. A sweep of 500 open sources (`data/matching/src/fn`) judged with and without it: 22
improve, 13 get worse and 464 do not change; four reach 0 only with it and use no helper: `JudgeRhythmPress` (0x1533B0), `CQueueOutputIop_CbWrite`
(0x1B2BE0), `RunBtnAsegs` (0x1488D8) and `OpenPauseMenu` (0x1B0290). Without the flag the allocator uses fewer callee-saved registers than retail
(`CQueueOutputIop_CbWrite` saves `$s0` to `$s6` where retail also saves `$s7` and `$fp`): the flag gives it the VU0 registers as an allocatable
class, which is what the original compiler had. The flag is therefore a per-function setting like the helper users', and those four are listed in
`config/us/vu0_regs.txt` (a whole file that holds one of them lists its start, as `make_whole_files.py --land` does). It is a global default for
nothing: 13 of the 500 get worse. `scorer.judge` caches by the effective flag (included header, `TRY_VU0=1` or a listed address).

## Other compiler flags per function (2026-11-13)

The same 484 open sources under 23 more flags (`-fno-gcse`, `-fno-schedule-insns(2)`, `-freduce-all-givs`, `-fno-rerun-cse-after-loop`,
`-fno-cse-follow-jumps`, `-fno-expensive-optimizations`, `-fforce-addr`, `-fno-rerun-loop-opt`, `-fno-strength-reduce`, `-fno-force-mem`,
`-fno-inline`, `-fno-regmove`, `-fno-caller-saves`, `-fno-thread-jumps`, `-fno-defer-pop`, `-fno-function-cse` and others; this compiler rejects
`-fno-cprop-registers`, `-fno-delete-null-pointer-checks`, `-fno-guess-branch-probability`, `-fno-if-conversion` and `-fno-peephole2`).
140 functions improve under at least one, but no function reaches 0 and only nine end at a score of 12 or less:
0x159A20 (3 to 1, `-freduce-all-givs`), 0x1C9058 (6 to 3, `-fno-schedule-insns`), 0x1C41B8 (5 to 4), 0x1A5D98 (7 to 5,
`-fno-schedule-insns2`), 0x20FC60 (11 to 5, `-fno-schedule-insns`), 0x1DDB08, 0x13AC18, 0x2314D0 and 0x139250 by one to four. The broad flags each
make 100 to 380 of the others worse. So there is no flag to adopt; those nine are the leads if a function-level flag list is ever added for the `-f`
options (only VU0 and `-fmove-all-movables` have one).

**Wave I12G: the list exists now, and most of the leads were not flags.** `config/us/function_flags.tsv` (address, flags, note;
`compile_unit.flags_for`) gives one function extra compiler options in `try.py`, the scorer, the PAL check and the build (`--flags=...`;
a whole file has one flag set and takes none from it). The nine leads went to three Opus workers. Four of them matched, and for none of the four did
the flag matter: 0x159A20, 0x20FC60 and 0x1C41B8 match under the default flags (the sweep's improvement was a weaker draft's artifact), and 0x1A5D98 needs
the second scheduling pass that `-fno-schedule-insns2` removes (retail's prologue order). `-fno-inline` (0x2314D0) stops the shared helpers from
inlining, so no source can match under it. Three functions do depend on their flag, and stay near misses at 8 to 12: 0x1C9058 and 0x139250 (`-fno-schedule-insns`),
0x1DDB08 (`-fno-expensive-optimizations`: without it the address is built after the first call); 0x13AC18 (`-fno-gcse`) gains two words. Those four rows are what
the list holds. Lesson: a flag that lowers the score of a draft is a hint, not evidence; take the flag off first and match the function without it.

## Open questions

- ~~Which cutoff: 5% (sly1's top) or 10%?~~ Decided 2026-11-12: 10% (below). 20% waits for a second pilot.
- Should the inline kind be decided by tooling alone, or confirmed per function by a compile?
- Do we adopt before the 80% target, or after, so the headline does not move twice?

## Cutoff raised to 10% (2026-11-12)

Maintainer ruling (Theo, 2026-11-12), after two scratch pilots (workers in a scratch folder, nothing landed, every score re-run by the
lead with `try.py`, `TRY_VU0=1`; about 12 compiles per function at most):

| Band (framed VU0, MMI, system share) | Functions tried | Score 0 | Others | Compiles per function |
| :--- | ---: | ---: | :--- | ---: |
| 5 to 10% (160 to 344 bytes) | 10 | 10 | | 3.3 |
| 10 to 20% (408 to 632 bytes) | 10 | 2 | 1, 2, 5, 8, 35, 38, 46, 67 | 9 |

- The 5 to 10% band meets the decision rule written above ("most reach score 0"): all ten matched with the helpers of
  `include/vu0inline.h` that existed, and no new helper. The cutoff is now `INLINE_SHARE = 0.10` in `scripts/classify_blockers.py`.
- The 10 to 20% band does not meet it. Its misses are the compiler's own choices around the vector code (frame shape, loop
  rotation, strength reduction, scheduling), not missing helpers. It stays a blocker for now; a second pilot on fresh functions
  decides 20%.
- What fixed the near misses and held across functions: a QW local that is still needed after the vector op; a
  `union VU_SCALE { QW q; VECTOR v; }` declared before it when retail stores the scalar quad on the stack; locals declared in
  retail's stack order (a one-element `QW x[1]` for an in-memory slot); loop-invariant globals loaded into locals; an `unsigned`
  loop counter; a `static inline` wrapper around a repeated constant compare (stops GCC keeping the constant in a saved FPR).
- Helpers the pilots found that no file has yet (each needs more than one user before it lands): `DotProduct` (two-vector dot, the
  `SquaredLength` instructions with two operands), `VectorMinXyz` and `VectorMaxXyz` (`vmini.xyz`, `vmax.xyz`), `CrossProduct`
  (`vopmula.xyz` + `vopmsub.xyz`, ACC in one asm), `BlendX` (`vmulax.xyzw` + `vmaddx.xyzw`, two users), `ScaleByReciprocalX`
  (`vdiv`, `vwaitq`, `vmulq.xyzw`, two users) and `TransformVector` (`vmulax.xyz`, `vmadday.xyz`, `vmaddz.xyz`).
- `ScaleAddTwoX` (2026-11-15; `vadda ACC, vf0, a`, `vmaddax ACC, b, sb.x`, `vmaddx r, c, sc.x`: a + b * sb.x + c * sc.x), two users:
  `PxpFindJtBestEdge` (0x199D48) and `UpdateVehicle` (0x1D19A8) give retail's three instructions and vf numbers (vf2/vf5/vf3/vf1/vf4 and
  vf1/vf5/vf2/vf3/vf4); both write sb then sc through one `VU_SCALE` slot. Retail has 28 such sequences, 26 of them in permanent blockers.
  Neither function matches yet (46 and 43 words).
- Measured effect of the change (2026-11-12): inline functions 75 to 219 (180,184 bytes), final blockers 888 to 767 functions, 329,784 to
  239,036 bytes left out. Headline code 72.52% to 66.86% (NTSC-U), 69.16% to 63.77% (PAL): the 144 functions (97 KB) enter the
  denominator while the matched bytes stay the same, so the fall is about 5.7 points, more than the 2.5 first estimated from the 2026-11-08
  audit (whose base was the old, smaller denominator).

## VU class temporaries (ruled 2026-11-29, Theo: "Reclassify")

A framed function that builds Sony's `VU_VECTOR` temporaries (a `jal` to the 8-byte constructor at 0x2564B8, `func_002564B8`, `__9VU_VECTOR`) is the inline kind whatever its share of
VU0 instructions: it is compiled C++ whose inline vector operators are VU0 code in the compiled body. The 10% cutoff keeps applying to everything else (the 25% question above
stays open and is not what this rule decides). `scripts/classify_blockers.py` (`uses_vu_class`): 17 functions moved from blockers to the inline list (812 to 795 blockers, 219 to 236
inline), among them FtndCptnSquishConstraint 0x223A10 (42% VU0) and FObstacleContainsPos 0x1BC9F0 (23%), which reach 0 with a `PlaneDistance` helper and a shared `VU_VECTOR` class
(notes in docs/matching/ideas.md, 2026-11-29). A frameless function that calls the constructor stays a blocker. Measured: `classify_blockers.py --guard` finds 0 of the 5,740 matched
functions outside the helpers; the headline code percentage moves when `make objdiff` and `make readme` next run (the 17 become to-do), which the next landing does.

## Helper-covered VU functions (ruled 2026-11-29, Theo: "Approve", on the recommendation to stage it)

The inline kind also takes a small framed function whose VU0 arithmetic every shared helper already emits, whatever its share: `scripts/classify_blockers.py` (`helper_covered`).
The helpers' asm blocks (`include/vu0inline.h`, `vu0class.h`, `ps2inline.h`) give the mnemonic sequences (with field masks: `vmul.xyz` is not `vmul.xyzw`); the loads, stores and
moves around them (`lqc2`, `sqc2`, `qmtc2`, `qmfc2`, `por`, `mtc1`, `mfc1`) are the compiler's. A function with an MMI or system instruction stays a blocker, and so does one over
`HELPER_COVERED_MAX_INSTRUCTIONS` (200 instructions, about 800 bytes; it was 100 from the pilot's sizes and was raised on 2026-11-29 after waves c14 and c15 confirmed the rate: 40 of 58 functions of the three waves reached 0). Measured on the tree of that day: cap 100 gave 334 inline-kind functions (213,688 bytes), 150 gave 357, 200 gave 366 (230,872 bytes), 300 gave 371, so 200 is where the curve flattens: 32 functions (about 17 KB) more than 100.

Why: the 10% share was a proxy for "needs asm no helper emits". Pilot c13 (18 of the smallest covered functions, six Sonnet workers, nothing landed): 15 reached 0 with the existing
helpers (`VectorAdd`, `VectorSub`, `CrossProduct`, `DotProduct`, `VectorScaleX`, `TransformVector`, `TransformPoint`, `ScaleAddX`, `VectorHolderFromFloat`), most on the first compile, at shares
from 14% to 67%: the three misses were a missing `VectorHolderFromWord` (a `VectorHolderFromFloat` with a general-register word) and two scheduling ties. Mnemonic coverage ignores
operands, so it is an upper bound: 98 of the 363 framed VU blockers move at this cap (blockers 795 to 697, inline 236 to 334; 164 framed blockers are covered at any size).
Measured: `classify_blockers.py --guard` finds 0 of 5,751 matched functions outside the helpers. The headline code percentage drops from 79.85% to 78.49% until the 98 are matched (their 20,420 bytes join the denominator: 1,177,172 to 1,197,592).

## VectorHolderLoadWord: a bare `lw` into a holder (ruled 2026-11-29, Theo: "Let's say yes", on the c17 study)

`VectorHolderLoadWord(const u32 *)` is one `lw` with a `"=*r"` output: the word lands in the low 32 bits of a quadword holder and the upper bits keep whatever the register held, as `QuadFromFloat` does with `mfc1`. GCC can emit `lw`, but no C form loads a word into a
quadword without extending it (`(QW)u32` gives `lwu` plus `por`, a union goes through memory). `"=*r"` hides the register class from regclass, as `LaneXMoved`'s `"*r"` input does, so the holder keeps the VU class its users give it: across a call it lives in its stack home and reload writes
the loaded register there with `sq` (retail: `lw $v1; sq $v1,0x20($sp); lq/sq; lqc2` after the call). Measured on two functions (0x1375D0 16 to 4, and to 0 with the frame lever of docs/matching/levers.md "Reading retail's stack frame into source"; 0x1457A8 72 to 70) with all 44 control sources unchanged. A class it does not cover: a word
that must share its address register (0x20BB58, 0x1C3A08) is a local-alloc lifetime rule, not a helper.

## VectorHolderFromMemory: `qmtc2.ni` from a float read through its address (ruled 2026-12-10, Theo: "Accept")

Retail has `lw rX,off(rX); qmtc2.ni rX,$vfN` at 14 sites in 13 functions (0x138660, 0x138970, 0x19EA00, 0x20B868, 0x20C7E0, 0x14E6D0, 0x185E40,
0x190C58, 0x1A0720, 0x1A7E60, 0x209618, 0x20CB28, 0x224380), none matched before: the float is loaded into the register that held its own
address, which dies there. That is a reload load. `VectorHolderFromMemory(const float &)` is one `qmtc2.ni` whose input has the constraint
`"rV"`: the `V` letter lets the operand stay a MEM through expand, and reload then loads it for `"r"` and reuses the dying address register.
With plain `"r"` (or `VectorHolderFromWord(*(u32 *)&x)`) expand gives the input a fresh pseudo (`lwc1; mfc1 $v0; qmtc2.ni $v0`). The value
must come by reference: by value it is a pseudo before the asm sees it. One instruction, no register pin, no `"memory"` clobber, no `volatile`;
the precedents are `LaneXMoved`'s `"*r"` input and `VectorHolderLoadWord`'s `"=*r"` output (constraint letters that change what reload does).

Measured (2026-12-10) on two functions to 0, both landed: `GetJtPipeCpdefi` 3 to 0 (control: the same by-reference helper with `"r"` scores 7)
and `ApplyAnimrefMotion` 2 to 0 (the scale is a `VectorHolder` local assigned from the helper and then from `VectorHolderFromFloat(-1.0f)`; calling
the helper beside a separate scale local adds a second 16-byte holder slot, frame 0x70 against retail's 0x60). The other sites, whose remaining
differences are other ties: `0x20B868` 5 to 2 (a delay-slot scheduling tie), `0x190C58` 12 to 10, `0x224380` 2 to 5 (the site is fixed, three
scheduling words appear), `0x20CB28` 19 to 20, `0x138970` 39 (both sites now retail's), `0x138660` 50 (`lw $s2,0($s2)` where retail has `$s3`,
a separate allocation tie). `0x1A7E60` already matches the site in plain code, so the helper does not apply there; `0x14E6D0` and `0x20C7E0`
are raw-asm drafts; `0x185E40` and `0x1A0720` are permanent blockers. Use it only where retail has `lw rX,off(rY); qmtc2.ni rX`, the base register live or dying (widened 2026-12-18: `SetStepGravityRatio` 0x204DA8 loads `lw $v1,0x260($s0)` with `$s0` live, plain word holder 11, float holder 12, this helper 0). No bare-`QW` twin yet: add `VectorFromMemory` when a source needs it.

## Scheduling helpers: a pilot, closed at two sources (2026-11-30)

Not an instruction the compiler cannot emit: two helpers that emit nothing and change what the allocator and the scheduler choose
(`SchedulingBarrier`, `REGISTER_FENCE`, `REGISTER_FENCE_FLOAT` in `include/ps2inline.h`). Ruled by the maintainer as a pilot (cap ten), closed at two
sources on 2026-11-30 and reviewed; last resort only, each use tagged `// fence-ok: <what it fixes>`, reported separately in the README. The measurement is in
[../toolchain/fence-search.md](../toolchain/fence-search.md) (R&C3's placement search: 2 of 14 small tie walls to 0). The review is in the same file ("Review"). The two
sources stay; a third needs a new ruling, and a later plain wording of either replaces its helper.

## No cutoff: sly1-decomp's rule (2026-12-22)

Maintainer's ruling: follow sly1-decomp, which classifies by shape, not by share
(`source:sly1-decomp matching/docs/ASM_CLASSIFICATION.md`, "inline").

- A function with the compiler's frame is compiled C whatever its share of VU0, MMI or system instructions.
- A frameless VU0 leaf is compiled C too: sly1-decomp matched all of its game-code ones over shared helpers.
- Frameless system-only functions stay as ruled 2026-11-30 (at most 10%); frameless MMI functions, hand-written code
  and remnants stay blockers.
- A helper is one instruction, or one short sequence that recurs across retail's functions, written once in a shared
  header. It never reproduces the code of one function, and a function body still holds no asm.
- A microprogram interface helper may name one fixed VU register, one instruction per helper. sly1-decomp's
  exceptions for single functions are not adopted.

195 functions (148,032 bytes) moved from `blockers.tsv` to `inline_functions.tsv`: 187 `vu`, 4 `mmi`, 4 `system`.


### Helpers added after wave IB1 (2026-12-22)

Each is one instruction, or one chain through ACC, found in two or more retail functions: `VectorCopy` (`vmove.xyzw`),
`InsertLaneXIntoY`, `InsertLaneXIntoZ`, `InsertLaneYIntoX`, `InsertLaneYIntoZ`, `InsertLaneZIntoX`, `InsertLaneZIntoY`,
`VectorClearW`, `SumXyzInW` (`include/vu0inline.h`) and `JoinHighDoublewords` (`pcpyud`, `include/ps2inline.h`).
`VectorCopy` is tried on a function (`ClosestPointOnLine`, 0x11ED40: 28 to 2 words); the others are checked only for
the instruction they emit.

Not added:

- Chains found in one function only (`vmulax/vmadday/vmaddaz/vmaddw.xyzw`, `vmsubax`, the 3x3 product of 0x11BC00,
  `vmulx/vmuly/vmulz.xyz`): a helper would be that function's assembly. The two-scalar `vmulax/vmaddx` chain is
  `BlendX`.
- `vcallms` and `cfc2.i`: these microprograms read `$vf1`-`$vf8`, which the compiler allocates, so an interface needs
  register variables (ruled for `RenderGlobsetTree` only).
- `cfc2.ni` of the VU status register (`$vi29`, 0x2403D8 and 0x240338): a polled read needs `volatile`, which needs a
  ruling.
- The `vdiv` / `vmulq.xyz` chain of the matrix inverses (0x11B340, 0x11C318): retail schedules lane inserts inside it,
  so it cannot be one helper.

`BlendThreeX` (`vmulax/vmaddax/vmaddx.xyzw`, 9 retail functions) and `BlendFourX` (one more `vmaddax`, 3 functions) were
added after wave IB2.
`BlendThreeY` and `BlendThreeZ` (the scales in lane y and z, `MatMulMatTransMat` 0x11BC00) and `TransformVector4` (four lanes, four rows, 0x11C1A8)
were added on 2026-12-24 with one user each, as lane variants of a shared helper (exceptions.md).

## Helpers of 2026-12-22 (ruled by Theo)

- `VectorHolderFromValue(float)` and `VectorFromMemory(const float &)`: the `qmtc2.ni` of `VectorHolderFromMemory`
  with `"rV"`, with the float by value, and without the holder. Measured: `UpdateWrMatrixes` 12 to 0,
  `AddGadgetBurstWkr` 8 to 0, `UpdateVehicleAi` 10 to 0, `CposFindPath` 6 to 0.
- `InterleaveRows3` and `JoinColumns3` (`include/ps2inline.h`): the two MMI blocks of a 3x3 transpose.
- `DotProductSharingOnes`: `DotProduct` with no early clobber on its vector of ones, `FindCrvClosestPointAll` 2 to
  0. `DotProduct` keeps the clobber: `PrepareSwGroup` scores 4 without it.
- `vcallms` and `cfc2.i` with register variables: `0x1664A0`, `0x1684D0` and `0x22FAA0` were added to
  `RenderGlobsetTree` (exceptions.md). This replaces the "ruled for `RenderGlobsetTree` only" line above.

### Helpers added after waves K and M (ruled by Theo, 2026-12-22)

Each has a host form beside it and no register pin, `volatile` or `"memory"` clobber.

- `StoreLaneXWordMoved(void *, QW)` (`include/vu0inline.h`): `StoreLaneXWord` with `"*r"` on the vector, as `LaneXMoved` is to
  `LaneX` (`FJtStuck` 0x19A098).
- `VectorOnes()` and `SphereMacFlags(...)` (`include/vu0inline.h`): `vmaxw.xyzw` of `$vf0` w, and four planes against one sphere
  through ACC, ending in the `cfc2.ni` read of the MAC flags (`FInsideCmFrustrum` 0x14F850). Pass the point and radius directly:
  through `VectorFromQuad` it scores 10.
- `VectorHolderFromFloats3(x, y, z)` (`include/vu0inline.h`): the block of `VectorFromFloats3` writing a holder (`MatchSoXfMotion`).
  Since 2026-12-23 the second register of `VectorFromFloats3` is a `QW` output, not a `u32` (`UpdateKeypadInput`, `UpdateVehicle`); this one keeps `u32`.
- `TransformRows3(const MATRIX3Q &, const MATRIX3Q &)` (`include/vu0class.h`, C++): three `vmulax`/`vmadday`/`vmaddz` rows of a
  returned matrix (`SoHitTurner_Update`). The rows of `second` are read into locals first (`func_0022FD38`).
- `SplatLowWord(QW)` (`include/ps2inline.h`): two `pextlw`, word 0 into all four words (`func_00225300`).
