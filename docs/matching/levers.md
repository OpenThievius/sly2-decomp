# Levers: what moves a near miss

Source changes measured to take a near miss closer to retail's bytes, grouped by the round that found them. How a function is judged
(the score, walls, teams, the rulings that bound which of these are allowed): [matching.md](../contributing/matching.md). Every lever here still
obeys AGENTS.md "Plain C++" and [exceptions.md](../contributing/exceptions.md); the registry of measured levers is `config/matching/levers.tsv`.

## What usually fixes a near miss

Seen here (SN GCC 2.95.3 build 1.36, `-O2 -G0`):

- **A missing leading argument.** The callee takes `(a, b)` and the draft passes `(b)`: the register that should hold `a` is not set
  up, so the diff shows one extra or missing `daddu`. Count the argument registers the callee reads in retail.
- **A fifth argument** shows as an `addiu $t0, $a0, 0xC10` in a delay slot. It is `f(a0, a1, a2, a3, a0 + 0xC10)`.
- **Pointer arithmetic is scaled by the type.** `f32 *p; p += 4` adds 16; retail's 4-byte step is `p += 1`. Same for `s64 *` (`+ 2`
  is 16 bytes).
- **The unused middle parameter.** A function that reads `$a0` and `$a2` takes three parameters, the middle one unused.
- **128-bit returns and arguments** (`lq`/`sq`, `por $a0,$zero,$v0`): `typedef int QW __attribute__((mode(TI)))`.
- **A constant folded into a loop.** `bit = 1 << n` first becomes an `addiu`; write the loop with a counter and a bit that shifts.
- **Return type.** The first temporary after a call in `$v1` means the callee returned a value; `$v0` means it is `void`. `sltiu` is an
  unsigned compare, `slti` signed.
- **Branch sense.** Inverting the test text (`x >= 0 {A} else {B}` against `x < 0 {B} else {A}`) changes which arm falls through and
  how the delay slot is filled. Try it before anything else.
- **A hazard `nop` that is missing** is the assembler, not the source: see [assembler.md](../build/assembler.md).
- **A constant GCC keeps in a saved FPR across several calls** (frame 0x50 where retail's is 0x40, retail rebuilding `lui`/`ori`/`mtc1` at each
  call). Wrap the repeated call in a `static inline` function that holds the constant (`static inline int Near(float a, float b) { return
  FFloatsNear__Ffff(a, b, 0.0001f); }`, as `UpdateStreamAmbPositional` does): each inlined body is a block of its own to CSE. It took FK30CamAtPosition (score 8)
  and FK30CamAtTarget (7) to 0, and `PresetTarmissAccel` from 63 to 46; the draft that named this a wall was wrong.
- **A callee's argument that is already in place.** A callee declared `f(void)` that reads `$a0` matches in its own bytes, but the
  caller then compiles differently even when the argument is already in `$a0` (no move shows): the dependence graph changes and with it
  the prologue's save order. 0x23FE78 differed only in `sd s6`/`sd s7` order until `find_fde(limit)` got its real parameter
  (2026-11-12). Read the callee's first instructions for `$a0`-`$a3` before blaming the scheduler.
- **A store retail puts in a delay slot** must be a plain store: a `volatile` one never fills a slot. Keep the volatile read and write
  that one store through a plain pointer (`sceDmaReset`, 2026-11-12; the packet-writer lesson in [lessons.md](../contributing/lessons.md) is the same
  for a read).
- **SDK range: `sd` saves.** Retail saving with `sd` (not `sq`) means Sony's gcc 2.9; score with `TRY_ASSEMBLER=sony29` when the
  address is not yet in `config/us/sony_gcc29.txt`. `sq` saves in the range mean SN's compiler (0x2325E0 was listed by mistake). Sony's
  gcc also emits `mult1`/`multu1` from plain C: [compiler-identification.md](../build/compiler-identification.md).

Reported by other PS2 decompilations with the same compiler family (Ratchet & Clank 1, [rac1-decomp](https://github.com/OpenRAC/rac1-decomp)
`docs/LEVERS.md`, build 1.14 at `-G2`, so verify before relying on one):

- Statement order: the last independent store tends to be emitted first; the permuter finds the order faster than reasoning.
- Copies that survive CSE: reading a value twice (test, then assign), `n = h->count++`, re-reading a global at each use, one local per
  use for a constant that retail rebuilds.
- When retail copies an address into a second register, drop the pointer local and write the address out at each use.
- A plain `w = B + 12` is hoisted to the top of the function by GCSE; write the address where it is used.
- Return shape: `if (x < 0) return 0; return 1;` and `return x >= 0` compile differently; two identical `return x;` get cross-jumped,
  so assign in each arm and return once.
- Struct and array access: a member load can move above stores that a cast pointer's load waits behind; `a[2]` folds the offset
  into the load, a cast pointer does not. Give structs their real member types (an all-`u_char` struct copies with `ldl`/`ldr`).
- `addu` operand order follows how the sum is written: `T[i].f` base first, a scaled index kept in its own local gives base first.
- A division by a constant that is not a power of two is a real `div` with a zero check; a power of two gives the `sra` bias idiom.
- `movz`/`movn` only appear when the arm sets a full register from a register; a memory source keeps the branch.
- `volatile` keeps an access out of a delay slot and fixes store order; a redundant reload next to an unfilled delay slot is a sign of it.
- Loops: an explicit zero-trip guard (`if (i < n) { do { } while (...); }`) puts the invariant between the test and the loop head;
  separate counters for unrelated uses; an explicit `off += 4` keeps the address from being strength-reduced.
- Register allocation follows `floor_log2(refs) * refs / live_length`, highest first; splitting a statement raises the reference
  count, and block-local temporaries per case change it again.
- Stack slots follow when a variable becomes addressable; declare shared buffers once at the top.
- Switches: GCC builds a jump table only with five or more case nodes; a `case` equal to the default is dropped.
- `long` is 64 bits and `long long` 128 bits; a `dsll32`/`dsra32` pair is a 64-bit value narrowed to `int`.
- Compiler diagnostics: `-da`, `-dL`, `-dS`, `-dG` dump the RTL passes.

Reported by OpenThievius (Sly 1, same SN 2.95.3 family, [sly1-decomp](https://github.com/OpenThievius/sly1-decomp) `docs/matching/workflow.md`).
Each one below was re-checked here on a small control compiled with `compile_unit.py` (2026-11-02); the ones that did not reproduce are listed after:

- **`Pair p = { a, b };` calls `memset`** (and saves two more s-registers around the call); assigning the members one by one does not. Write retail's form: a
  `jal memset` with `li a2,8` at the top of a function is an aggregate initialiser, and a function without it assigns the members.
- **`i * a` against `a * i`** gives `mult v0,a0,a1` against `mult v0,a1,a0`: the operand order of the source is the operand order of the `mult`.
- **`switch` on 0, 1, 2 against an `if` chain** compile differently: the `switch` makes a compare tree (`beq`, `slti`, `b` + `nop` to a shared return), the chain
  gives `bnez`, `beq` and a `movn` for the last arm. Below five cases there is no jump table, so which one retail has is told by that shape, not by a table.
- **`(unsigned char)*p++` passed straight to an `s8` parameter** keeps the `lb` test and the `lbu` load apart and makes a `bnez`-over-body loop; a `u8 c = *p++`
  local folds them into one and gives a `beqzl`/`bnezl` loop. Try the local when retail has one load, the cast when it has two.
- **`extern int T[][2]` read as `T[i][1]`** gives `lui`, `sll`, `addiu`, `addu`, `lw 4(v1)`; `U[i * 2 + 1]` gives `ori a0,a0,4` and a different add order. For a stride-8 table
  of pairs, try the 2-D declaration (or a pair struct) before the flat one.
- **Scaled index first in an address sum (2026-11-16, `AddSpawnerOffset` 6 to 0).** `(QW *)(index * sizeof(QW) + (u32)offsets)` puts the `sll` result as the first operand
  of the `addu`; every pointer form (`&items[n]`, `n + items`, `n[items]`, `slot += n`, char* casts) puts the array base first and swaps the registers. Take the counter
  store into the `if` as `index + 1` so no variable crosses blocks. The `(u32)` cast only fixes the operand order: say so in the commit (same kind as `GMin`).
- **One `switch` arm per case instead of a shared case group (2026-11-16, `bevy_splice_bif_ref_op_eqv` 6 to 0).** The arms compile to the same code and merge after
  allocation, but before it a reference has more uses and a longer life, which moves the global-alloc order. Keep the GNU named-return form (`CRef f(...) return ref`) when
  the draft has it: the pointer-return form schedules `sll` before `lui` in the jump-table dispatch.
- **A `long` truncated to `int` at the return leaves the delay slot empty (2026-11-16, `func_002358A0` 2 to 0).** `return (int)x` is one RTL step that prints as
  `dsll32` + `dsra32`, and the delay-slot filler takes single-instruction steps only. Compute `fixed = x << 32` in each branch and `return fixed >> 32`: gcc merges the
  `<< 32` tails at the join and the `>> 32` fills the `jr` slot. With the shift in the return's own block the pair folds again. Not the volatile-store wall.
- **A second rodata table in the object (2026-11-16, `_extensionAndUserData` 1 to 0).** A local initialiser (`handlers[11] = {...}`) puts an anonymous `.rodata` table of relocated
  words in our object, which the scorer can never resolve to retail's address (`rodata_matches` rejects a relocated constant). When the table already lands from data
  (`src/rodata/`), copy it from that global (`struct { void (*handlers[11])(Ctx *); }` extern, then a local copy) instead of defining it again.
- **Re-run `try.py` on every source a `make search` commit touched (2026-11-16, `__udivdi3`).** A committed swap of `quotientLow` and `quotientHigh` in the
  zero-denominator branch scored 8 (first mismatch +0x3ec); the previous order scored 0. `make unit` did not flag it, because `link_image.py` held the function back from
  `build/image/seed.json` (see "Held-back functions" below).
- **Held-back functions (2026-11-16).** `link_image.py` seeds from the last run and does not retest a function it held back for a difference; `make unit` then keeps
  saying "from assembly" after the source is fixed. Run `.venv/bin/python scripts/build/link_image.py --fresh` after repairing one (it reads `build/image/seed.json`). `make elf` rebuilds the unit objects first; `link_image.py` alone does not.
  A matched function that never became a link candidate (no object, a vtable of its own, rodata that cannot be placed; a class whose vtable gcc 2.95 emits inside the unit has no key function: redeclare one non-inline virtual in it and the vtable becomes an external at retail's address, as in `NewBlipg` and `NewHbsk`; a jump table or a float next to one no longer counts: `retarget_rodata` checks it against retail) is in `build/image/skipped.tsv` with
  the reason, and `make unit` prints it. A string literal the scorer masks can still be wrong: `snd_GotReturns__Fv` scored 0 with `"...from the \n"` where retail has
  `"...from the IOP!\n"`, and only the rodata comparison of the link saw it.

Not reproduced here (no change in the control): `__builtin_fabsf(x)` against `x < 0 ? -x : x` (both give `abs.s` with `-ffast-math`), and a store through
`*(int *)((char *)o + 0x708)` against a member store (same code for three stores). They may matter in a larger function; don't start with them.
Already covered above or in the rounds below: the `[a..z]` to `[b..z, a]` store rotation, `sp[N]` sizing from the frame, the hidden leading argument, the dead local for a frame
with no stores, callee return type, and Sonnet on a near miss with the diff in hand (theirs: 40 of 92 matched, 43%, against 28 of 420 when Haiku retried).

## Lane helpers (2026-11-17)

Take a lane of a quadword with the one-instruction helpers of `include/ps2inline.h`, not `LaneX(RotateWords3(v))`: `LaneYInGeneralRegister(v)`
(prot3w, mtc1 left to GCC) for y and `LaneZInGeneralRegister(v)` (pextuw) for z. `SetLoEulerDegrees` went 15 to 0 (x, y, z each times the same
constant, then `VectorFromFloats3`); `UpdateVehicle` 31 to 22 and `bevy_ui_binoc_recon_202d38` 136 to 123. Where a draft still reads a lane through
`RotateWords3`, try this first. An inline accessor for a global (`StepSeconds(&g_2dded0)`) helped `CalculateEmitdvMatrix` (33 to 6) and did not transfer
to 0x173D18 or 0x216750.

## Locals and arms that moved a near miss (wave S14, 2026-11-17)

Measured on drafts, none yet a control that took a second function to 0: check the retail signature first (`ActivateCplook` takes one
parameter; the wrong three-argument prototype hid a 28 draft that is now 10). Two locals for the two uses of one global's address (a pointer
used for the first call, a second declared just before the later use) removed an early `%hi` hoist; two locals for two emitters in place of
one reused local fixed an s1/s2 swap. An explicit empty `case 1: case 2: break;` arm gave `UpdateDependentTaskState` retail's switch tree (22 to 15).
An old draft's score is no baseline when its callee prototype was wrong: fix the prototype and re-score before comparing.

## Levers from the IDEAS round and the Sly 1 pass (2026-11-27)

- **A prototype fault looks like a register tie.** `FStartSpriteDepthInstance` (0x214100, wall `tie`) scored 4 because `StopSpriteInstance`
  was declared `(SPRITE *)` and retail passes `iinst` in `$a1`: with `(SPRITE *, int iinst)`, as its matched source has it, it scores 0.
  Before treating a wall as a tie, run `check_calls.py` and compare the callee's declaration with its matched source. The same pass found
  three walled drafts (0x1C9058, 0x11D508, 0x122CE0) whose recorded scores rested on a wrong or steering prototype.
- **A record filled through an inline setter in offset order.** `StaticInitLoadingLogo` (0x1C9688): `SetRgba(&part->rgba, r, g, b, a)`
  storing the four channels in order gives retail's memset-then-stores sequence and scheduling (65 to 0); direct member stores scored 112.
- **A lone `if (c) x |= K;` becomes `movn`; retail has a branch.** Write the store in both arms (`if (c) *slot = tag | K; else *slot = tag;`):
  `LoadSprBuf` 45 to 34, the branch and its delay slot match. Reading a global once into a local removes a PRE-hoisted `lui %hi` before a loop
  (45 to 35).
- **A clamp.** `v = K; if (K < c) v = c;` gives retail's `slt; movn`; the ternary `c > K ? c : K` gives `addiu K-1; slt; movz` (`0x1BE398`).
- **Delay slots of the SDK range** are a build rule now (`scripts/build/delay_slots.py`, docs/build/assembler.md): a volatile store before
  a `jal` or return goes into the slot. Three matches, and the old `toolchain` walls on it were removed.
- **Do not trust a score 0 from a search without reading the source.** `tsearch` reached 0 on `0x1D54B8` with a local `CRef` of 16 bytes
  (`int pad[2]`); the real `CRef` is 8 bytes and the honest form scores 20. A padded local copy of a shared type is the banned form even
  when `check_source.py` passes.
- **Measured and struck** (do not retry without a new reason): `"+j"` and `"0"` ties on `ScaleByReciprocalX` (they break the matched
  control `DetonateBomb`, 0 to 7), `"+j"` on `ScaleAddX` (no function has the symptom), a lui-carry symptom (zero such diffs in 5,618 stored
  diffs), `-fexceptions` against `-fno-exceptions` in the SDK range (`.c` already decides it), `const` references and float locals for loop
  weights, an index loop against a running pointer, `do`/`while` shape pairs, a named literal for a stride, a typed `HITFX` record for
  reloads (28 against 9), a goto back edge with an invented second use of a global (early `lui` appears, score 32 to 100).

## Levers from the 1 to 3 KB drafts (wave L18, 2026-11-18)

Seven Opus workers, one function each, 12 compiles: two reached 0 (`FlushRenderRecords` 45, `UpdateSwTargetList` 54), `DrawRhythmHud` 38 to 2,
`CSm_LoadFromBrx` 39 to 3. What moved them, each measured on the function named, none yet a control that took a second function to 0:

- **Function-scope locals, C style.** One `LO *plo` and the loop temporaries (`ptgtNew`, `itgtNew`) declared at the top and reused by both
  loops gave retail's register homes (`UpdateSwTargetList` 21 to 0; `CSm_LoadFromBrx` search loop). A fresh local per loop did not.
- **Read each callee's own disassembly for its prototype.** Return type (`void` against `int`) and the width of a tested field (`lw`
  against `lh`) cost about 30 words in `FlushRenderRecords` (15 to 3); `GSmooth` takes five arguments, the draft passed three.
- **A table of pairs as `T x[][2]`**, not an array of `{begin, end}` structs: retail's base-first `lw 4` and the folded `%hi/%lo` come
  from the two-dimensional index (`FlushRenderRecords` 45 to 15).
- **`int grf = p->flags; if (grf & 1)`** gives `lb`; a direct `signed char & 1` compiles to `lbu` (`CloneGlobset`).
- **The existing inline `CTextBox(x, y, dx, dy, rgba)` constructor** and separate `Text` locals in place of an invented frame struct
  (`DrawRhythmHud` 38 to 2, from `GadgetMenu_DrawSlotLabels`).
- **A `for (int c = 1;; c++)` round loop** puts `c++` in the `bnez` delay slot as retail does (`CSm_LoadFromBrx`).
- **Rewrite from the block structure, not the statement order.** All five near misses had 100 to 300 earlier runs of permutations;
  the two matches and the two 2-to-3 results came from new types and locals, not from reordering.

Ended near, with a row in `config/matching/function_status.tsv`: `UpdateJtLootSave` (hi-only hoist), `CloneGlobset` (global-alloc tie),
`DrawRhythmHud` (sched2 tie), `CSm_LoadFromBrx` (`-fmove-all-movables` against the group loop), `PsenseFindNotice` (VU0 register tie).
`check_source.py` does not catch an unused steering argument (an old `UpdateJtLootSave` probe scored 0 with one): a reviewer must.

Second round (wave W18, 2026-11-19, five `register`-class drafts with 195 to 326 earlier runs): three reached 0 and two of them were wrong
prototypes, not allocation: `ConstructRipOfType` had a steering third parameter (retail's result is an uninitialised local that global alloc
puts in `$a2`), and `GetCmCpdefi` took a float no slot-50 override reads (the extra `$f12` move lengthened the vtable pointer's life). Check
a draft's parameters against its callers and the sibling overrides of the same vtable slot before anything else. `CombineColorTransforms`:
a term that must not share the result's register gets its own function-scope local, with the product written first (`pm * s + pa`).
Counter-example: a shared function-scope index lengthens the live range and loses global-alloc priority (`CAseg_LoadFromBrx`, 15 against 6):
reuse locals only where retail's live ranges overlap. Note: `data/matching/include/` is the source of `include/` (`make src` copies it
over): edit both, or a header edit is undone.

Third round (wave X19, 2026-11-19, callee-signature mismatches from `build/check_calls.tsv`): four of four workers got a result, three matched.
`UpdateSearchBeh` (`SetGoalTarget` takes `GOAL *` and a target; one `fRequest = 0` after the inner if/else, not one per branch, keeps GCC from
merging the two `SetSearchState` tails), `bevy_player_p14_jts8_enter` (the made-up third argument of `SetBentleyState` was the only thing
putting `self` in `$a2`; case 13 through the same inline as its siblings and a block-local `pjtOwner` in case 16) and `HandleStgSwitchContacts`
(scores 0 only under `-fmove-all-movables`: listed in `config/us/move_movables.txt`). `ApplySpriteKeySounds` is a wall: the registry's 23 was a
steering argument, the legal draft scores 59 (loop.c merges two identical in-loop multiplies). A check_calls flag can be false:
`FStgSwitchDone(STG *)` is right though a matched file defines it `(void)`, because retail sets `$a0` before the call.
Measured and closed: a typed `SAVE` global does not unlock the hi-only hoist (retail never reads a member through the hoisted high register;
`StoreAudioModeInSave` is typed and still walled), and none of the 26 flag variants of `flag_sweep.py` moves `ApplySpriteKeySounds` (best 42 with
`-fno-omit-frame-pointer`, a frame change, then 53).

Fourth round (wave Y19, 2026-11-19, ten drafts from the non-blocker part of `build/check_calls.tsv`; blockers are in `config/us/blockers.tsv`, so queue
through `claim.py` to filter, not by reading `walls.tsv`): four matched (`BlendPrevFrame`, `func_00136530`, `PpathFindBootyOid`, `CLo_Clone`), six
ended near. New levers, each one measurement: a missing 0x640-byte buffer local that retail passes on (`BlendPrevFrame`, frame 0x80 to 0x6C0); a clock
global typed `{t, dt}` as the matched sibling has it (8 to 1); an inline wrapper that retail also has out of line (`RefGetGameSaveValue`, stops loop.c hoisting
`&path`); a `union VU_VECTOR { QW q; VECTOR v; }` position array stored through `.q`, which marks the store as in-struct so it no longer aliases a global (17 to 6);
`Aligned(ALLOCREQ *)` setting `cbAlign` through the pointer (61 to 17); a class with a destructor and a declared copy constructor for a callee that returns
it in memory (`CLo_Clone`); `if` forms for clamps, which give `movz` and a cross-jumped `and`, where a ternary gives MIN or an extra copy. A check_calls flag was false
for `CFrame_AddParent`, `bevy_splice_frame_set_parent` and `FStgSwitchDone`: confirm each with the disassembly.
Four functions (`ApplySpriteKeySounds`, `PumpCd`, `LoadSegChainsFromBrx`, `PleaseAcquire`) end where retail sits between loop.c's default hoisting and
`-fmove-all-movables`: one lever for that class would take several to 0.

Fifth round (wave V20, 2026-11-19, 30 workers on the non-blocker drafts of `build/check_calls.tsv`; Sonnet up to 500 bytes, Opus above): 17 reached 0.
Eleven of them were prototype or argument bugs the flag named; the rest were levers. Measured on the function named: a chained zero assignment
`a = b = c = ... = 0.0f` stores the outermost target first and the rest innermost-first, and a `float` zero store needs the chain (separate `0.0f`
statements emit `sw $zero`) (`UpdateBinoc`); a named pointer bound to `halves + fOther` fixed a commutative operand order that every expression form
left (`AdjustStepXps`); `do { state = x->state; switch } while (x->state != state)` gives a latch with the reload in the `bnel` delay slot (`UpdateKeypad`);
`int` loop counters and `if (cIn <= iend0 + iend1)` keep a sum out of the result's register (`ClsgMergeAlsg`); a `jr` delay slot the split cut off is a
tail merge: `config/matching/merges.tsv` with `lead end members` (the 0x258-byte `ClsgMergeAlsg` was a size wall, not code). Four functions reach 0 only with
`-fmove-all-movables` (`HandleStgSwitchContacts`, `UpdateKeypad`, `GoalIdle_Update`, `FStartSpriteLabelInstance`, `RefOpFilter`: rows in `move_movables.txt`) and
one with the SDK assembler (`PrepareCdNCommand`, `sony_gcc29.txt`, with a `volatile` semaphore id marked `// volatile-ok`). Placement new
(`operator new(unsigned, SLOTHEAP *)` calling the slot-heap allocator) gave retail's loop-preheader `lui` (`PaloAbsorbWkr`, 7 to 0): not tried on the call-argument
hi-only functions. Whole-file landing: `make land` cannot merge a function whose types clash with its file's; suffix the clashing declarations `_<ADDR>`
by hand (an 8-byte `char ref[8]` stands in for `CRef` when the file has its own `CRef`), then `make land ONLY=` registers it.

Sixth round (wave U21, 2026-11-19, 39 workers on the next tier of `build/check_calls.tsv`: argument mismatches first, then typed globals): 19 reached 0,
20 ended near. What the matches show, each one measurement on the function named. A flagged argument count is true in about three of four cases and false
when retail only sets a register the callee ignores (`PosSpawnerFocus`, `PsmtChooseSmAny`, `free(void *)`, `CRef_SetS32`): read the callee's disassembly,
not the count. Typing a global (`SW`, `SAVE`, `LM {gMin, gMax}`, `CLOCK {t, dt}`, `SLOTHEAP`) is usually neutral alone and necessary beside the real fix;
the `D_FLT_` names fail the link check (use `D_<ADDR>`). Counted-pointer handles (`PairHandle`, `CFramePtr`, `SIDEBAGPTR`) with an inline destructor and a
declared copy constructor reproduce a return in memory and the release block (`bif41_shuffle`, `UpdateSwCallbacks`, `CLo_Clone`); a `CRef` built as an
argument temporary (`SetSaveValueByName(CRefS32(n), ...)`) allocates the return slot first (`CreateSwSavePaths`; the `s7` there is `RO_002A8968`'s HIGH, not
`g_savedata`'s, so it is not a control for the single-use hi-only form: corrected 2026-11-19). A name-order lever: `static inline` helpers must be defined before use (`InitMeter`, 27 against 28). `if`/else forms with direct
stores avoid if-conversion to `movn` (`RefreshOptionItem`) and the ternary gives it where retail has it. `volatile` on an IOP-written return buffer, marked
`// volatile-ok`, keeps a store out of a `jal` delay slot (`snd_StartSoundSystem`). The g++-generated static initializer
(`expl__static_initialization_and_destruction_0`) is not written as a function: define the globals with brace initialisers under their retail address names
(`B_002DE5B0`, 8 hex digits, which `link_image.py` links), with union members where retail's store order shows a CLOBBER (sly1-decomp's finding) and the
records non-const so each is built in a temporary and copied.
Open pattern (not a lever yet): in the hi-only hoist class (`SetClueFound`, `StoreAudioModeInSave`, `UpdateJtLootSave`, `SetTaskState`, `SetGameCoins`,
`SaveJobVariables`, `SaveTaskVariables`) the hoist is missing only in the Bool-tagged `CRef` blocks of the two Save*Variables functions and present in their S32
blocks. Two functions (`CGc_Collect`, `PaloAbsorbWkr`) have an untouched 16-byte slot in retail's frame: one ruling on a typed dead local would decide both.
Resolved 2026-11-19 (wave W22): the dead-local question is answered by the rule already in "Rulings": an unused local is allowed as a real shared type
the original plausibly declared and retail's frame shows (`VECTOR vecUnused; // frame: ...`), never a padding array or an invented struct. An unused scalar
(`QW`) is dropped by GCC (42), a struct or `VECTOR` keeps its slot (0). That took `PaloAbsorbWkr`, `CGc_Collect` and `UpdateEmitter` to 0. An "untouched
16-byte slot" can also be a real typed value passed in a register: `func_00226370`'s was a `union VU_VECTOR euler` stored through `.q` in a `jal` delay slot.

Seventh round (wave W22, 2026-11-19, the best-scoring drafts without a `check_calls` flag, plus the seven hi-only functions): 10 reached 0 and 9 landed
(`ResetSaveKeepingOptions` scores 0 but its whole file defines its own 16-byte `CRef`: walled). New levers, each one measurement: duplicate each early exit's
destructor calls instead of sharing one `goto fail` tail, so `&stream` gets more references and wins `$s1`, then cross-jump re-merges the tails
(`PrepareBlotMovie`, 24 to 0: allocation priority is computed before cross-jumping); a draft's invented extra argument was the cause again
(`bevy_anim_keys_axis_segment`, an `int index`); a matched sibling renamed with swapped compares and a `CRef *pref = &pair->ref;` bound inside each arm
(`RefOpMinimum` from `RefOpMaximum`); a `do { ... } while (1)` first loop gives retail's unrotated shape (`LO_SetCloneId`, but it moves the registers);
the `g_2dded0` clock typing took `ActivateCplook` from 7 to 0 and has now helped six functions: a shared `CLOCK {t, dt}` header would remove many local copies.
The hi-only hoist class is closed as a wall for the single-use form (`SetClueFound`, `StoreAudioModeInSave`, `UpdateJtLootSave`, `SetTaskState`, `SetGameCoins`,
`SaveJobVariables`, `SaveTaskVariables`; 7 workers, about 15 probe forms each): every form expands HIGH and LO_SUM together, either both before the copy call
or both after it; `combine` will not merge the `lo_sum` into `$a3` across a call (not CONSTANT_P), `sched1` keeps it before the call because the HIGH pseudo crosses
no call, so retail needs a HIGH already live across the copy call at flow time, which CSE gives when the address is used twice (`SetVaultOpen`). In
`StoreAudioModeInSave` case 2 hoists and case 3 does not with the same source: position or CSE, not wording.

Loop-movable class, measured 2026-11-19 (nothing landed from it): the `-mvu0-use-vf0-NN` flag is binary here: `PumpCd`, `ApplySpriteKeySounds` and
`LoadSegChainsFromBrx` score the same for every NN from 0 to 31 (51, 53 and 20 against 51, 59 and 21 without), so docs/toolchain/loops.md's `64 + NN` threshold
does not hold for this compiler and no per-function NN is a lever. Declaring `PumpCd`'s four callees `__attribute__((const))` (so loop.c sees no call and
doubles the threshold) changes no hoist decision (106, worse). `-dL` on `PumpCd`: the loop has 126 real insns, the two constants retail hoists
(the 1 of `cslotFilled == 1` and 0xFFF) are "savings 1, life 1, not desirable", while the two with savings 2 move; so retail's loop-opt saw
`threshold * 1 * 1 >= insns`, a smaller loop (retail's body is about 115 physical insns with delay slots, ours 126 real): look for phantom insns
(`sign_extend`, argument copies) that inflate ours by 20 or more before looking for a flag.

## Levers from the second and third pass on near misses (waves Z30 to Z32, 2026-11-20)

Waves Z30 (55 drafts, 4 matched), Z31 (the 18 nearest, 7 matched) and Z32 (the 11 left, 9 matched, Opus). A near miss at 1 to 25 words is worth a
second and a third pass: 20 of 29 reached 0, each by a lever the first pass had not tried. One measurement each:
- **Run `permute.py` on the stores of one case** when the diff is the order of 2 to 3 stores (`JobMenu_BuildList`: 1 of 24 orders scored 0, after
  three passes of hand rewordings).
- **A prototype with an extra or missing argument**, not a register fix: the virtual method with a 4th argument made GCC copy `object` into `$a3`
  (`EvaluateAcgbl`, 12 to 0 once it was a real 4-argument virtual); the extra argument of an out-of-line constructor was a `void` return
  (`PairHandle_Init`, the `asm` label gives the retail symbol; exceptions.md). `memmove` with an `unsigned int` size dropped an `daddu`.
- **Operand order of one `addu`** (`IepSweepPathzoneCursor`): `agrf[word]` hands expand a MULT, which it puts first; a byte offset
  `(char *)agrf + (word << 2)` keeps `agrf` first. No typed form scored 0; keep the cast and say why in a comment.
- **A `static inline` helper with `unsigned char` parameters** adds the `andi 0xFF` before a byte store and keeps the alpha branch instead of `movz`
  (`FilterColorRgba5551`); a `static inline` that sets its slot pointer first and returns the call's field fixed a return-slot address (`SlotScreen_PickDefaultSlot`).
- **Two top-level loops, one after the other**, instead of the second inside the first `if`: GCC skips the second when the list is empty and fills the
  first delay slot (`RecalcSwXpAll`). A `while` with the next index computed first (`int next = i + 1; ... i = next;`) reorders two adds
  (`CBinaryInputStream_ReadGeom`). Indexing both arrays and stepping the counter after the last pointer step fixed a loop's register rotation.
- **One `GMax(0.0f, x)` inline (`a >? b`) keeps zero as the first `max.s` operand**; a `LM {gMin, gMax}` pair read through one inline loads both
  limits before the first test (`GetJmpLaunchVelocity`). An empty `case 0: break;` in a final switch gives retail's `slti`/`bnez` shape.

Landing a function into a whole file by hand (what `make land` cannot merge): suffix the function's private types, globals and callees with its address
(`g_save_1AD538`, the file's own convention), keep the file's declared signature and cast inside, rename the file's own struct when it clashes with a
header (`TGT`, `CRef`), and run `make_whole_files.py --land ADDR --source FILE [--dry-run]` on the adapted copy; a C whole file becomes C++ by itself.
`ninja` does not track `sw.h` as a dependency: a cached object hid a `TGT` redefinition in `LoadSwPzgraphFromBrx_file.cpp` for several rounds; after a
header change run `make elf` on a clean `build/` or touch the whole files that include it. `link_image.py --fresh` after any failed whole-file attempt:
a stale seed holds a file back as assembly and `make elf` still prints PASS.

## Levers from the shared-type pass (2026-11-22)

Rewriting matched code onto the shared headers, measured on the Splice bindings and the class waves:
- **The frame shows the types.** GCC 2.95 gives a struct or array local its stack slot at its declaration, and a scalar (`int`, `QW`, a pointer)
  only when its address is first taken, which for a call's out-arguments is after the call's return slot. A binding whose vector sat after its
  result `CRef` declared it `QW`; as `VECTOR` (a struct) it lands before, as in retail: 33 bindings of `new_100008` moved from score 3 to 31 to 0
  with that alone (a vector passed by value then goes as `*(QW *)&vec`). A 20-byte type array copies with a plain `lw` tail as `int v[5]`.
- **One variable for Decref then SetTag.** Retail destroys a result, sets its tag again and copies it out: `ref.Decref(); ref.SetTag(TAGK_Void);
  return ref;` on one `CRef`, not a second local.
- **A constructor's argument order is its load order.** `CRef(int n, TAGK tagk)` loads the value first, as retail does (`RefOpFindCallerBinding`).
- **A local copy named after a shared class is often another class.** Check size, vtable at 0xC and the class table: a subclass derives from the
  shared type and adds fields past its size; a misnamed type gets an honest name (a script object, a 2D affine, a list node); a field inside the
  base that one function reads on a guessed class goes through a local view (see Rulings).

## Levers from the module waves and the camera classes (2026-11-23)

Measured on the m2c module waves and the CM, CPLCY and RGBA passes (PR #75, #76) and the follow-ups after them:
- **A struct global against a scalar global changes scheduling** (CLOCK `g_2dded0`), and **member stores against cast stores** can too. A typed
  member store can let gcc hoist a float load: `SetEpselHint` kept a cast on `hint` only (typed it scores 13); `ShopMenu_InitPage` and `GoalGoto_Init`
  kept casts.
- **A typed sub-object pointer of a class makes gcc cache the base address.** `CM_Destruct` scored 24 with `&cm->k30cam` and 0 as one view or, once
  the policies were classes of their own, reading `cm->cplook` directly. Give each sub-object a class and read through the member.
- **A wrapper that adds an offset to argument 0 passes `a1` to `a3` through** (`FClipEdgeToPathzone` into `FClipEdgeToCg`): declare the callee with
  every argument the wrapper has, not a one-argument callee.
- **`#include` of a shared header can silently kill the compile.** A local `struct K30CAM` clashing with `cplcy.h`'s, or a `char g_cm[]` clashing
  with `cm.h`'s `CM g_cm`, made `ee-gcc` exit 1 with an empty message (`try.py` prints only `compile error`): bisect the includes, then the
  local declarations of the same name.
- **A constructor on a shared value type stays out of unions.** Adding `RGBA() {}`, `RGBA(unsigned)` and `RGBA(int, int, int, int)` to `rgba.h` left
  181 of 183 functions that use it at the same score, and broke the two (`RefreshSpriteInstance`, `AdvanceSpriteInstance`) whose frame-steering
  unions hold an `RGBA`: gcc 2.95 refuses a member with a constructor in a union. Those two need a matching rewrite first; four sources keep a
  local `RGBA` with constructors until then.
- **A header that must meet an opaque local type cannot include `types.h`.** `FillShaders` declares its own `struct QW;` (it mangles into the DMA
  methods' symbols, `types.h`'s `QW` is a 128-bit integer): `rgba.h` uses `unsigned char`, not `u8`, so the file can include it.

## Reading retail's stack frame into source (study c17, 2026-11-29)

GCC 2.95 hands out stack slots by three rules (dumps of our build: `-dr`, `.lreg`/`.greg`; `frame_diff.py` shows retail's frame next to ours). List retail's slots in offset order and read the source from them:

- **A local whose type has no register mode** (`VECTOR`, `VECTORQW`, `MATRIX3Q`, `MATRIX4`, arrays, the `ALLOCREQ` struct) takes its slot when its declaration is expanded, in source order, through `assign_temp`: any slot freed by an earlier block's end can be reused. So a slot shared with a
  temporary means one of these locals declared after the temporary's statement (or block) ended. A `QW`/`VectorHolder` is a TImode pseudo: no slot of its own unless its address escapes.
- **A `QW`, `VectorHolder` or scalar local whose address escapes** (passed by pointer, a `float` whose address is taken) gets its slot late, from `purge_addressof`, after all expand-time slots: it is never shared and sits above them. `QW vecRoot` passed by address sat at 0x10 after a temporary at 0; `VECTORQW vecRoot` took the temporary's
  place (0x1375D0 4 to 0).
- **A struct returned by value** lands in a temporary that lives for ONE full-expression (g++ wraps each in a temp level, a declaration's initializer included): two declared holders in consecutive statements share one slot. `X = F()` returns into a temporary and then copies into X (retail's copy after the call); `T x = F()` returns straight into
  `x`. A temp slot remembers the requested size, not the rounded size: a 16-byte temp cannot reuse a freed 8-byte `ALLOCREQ` slot until `combine_temp_slots` merges it with a freed neighbour; an inline function's frame is one temp rounded to 16 bytes, so an `ALLOCREQ` declared inside an inline (`PvAllocStackAligned(int cb)` owning its request, the
  precedent is `PvAllocSwCopy` in `PloFindSpawn_file.cpp`) gives a reusable 16-byte slot. Reload's spill slots come last.
- `ALLOCREQ` is 8 bytes (a 16-byte copy in `alloc.h` broke 0x143410, 0x16CAA0 and 0x1FF858 in a sweep of 151 sources): do not widen it to reproduce a frame.
- Measured: ApplyDzg 32 to 18, RenderSmack 48 to 16, CreateStuck 51 to 38, each with a frame distance of 0; OriginateParticles 25 with one inline allocator instead of `union { ALLOCREQ req; QW scratch; }`, the same frame and score (no ruling on the union is needed). The word-fed-to-qmtc2 class (0x20BB58, 0x1C3A08) is a local-alloc lifetime rule and
  needs a global pseudo, not a helper.

## VU0 near misses: two tricks measured (2026-11-12)

Both come from sly1-decomp's notes (ideas only) and were measured here on matched functions with `try.py` and `TRY_VU0=1`: take the
trick out, or change it, and read the score. They separate a score of 2 from 0 on code that uses `vu0inline.h`.

- **A scalar quad that retail stores to the stack is a union local.** When retail writes the scalar vector (`VectorFromFloat`,
  `QuadFromFloat`) to a stack slot and reads it back, declare `union VU_SCALE { QW q; VECTOR v; } scale;` before the other locals and
  assign `scale.q = ...`. A plain `QW` local stays in a VU0 register and the slot disappears. Removing the union scores
  `AdjustJtXpVelocity` 0 to 22, `UpdateSwFog` 0 to 14, `UpdateDancer` 0 to 12 (3 of 3, 2026-11-12).
- **Operand order of a helper decides which registers are shared.** `VectorAdd(position, cylinder)` and `VectorAdd(cylinder, position)` are the same value and
  different bytes (the cause is not measured; only the effect is). When a VU0
  function is at 2 to 4 with a swapped `vf` number, swap the operands of every commutative helper (`VectorAdd`, `DotProduct`,
  `VectorMultiplyXy`) before anything else. Swapping them scores `Member_GetRandomPos` 0 to 2, `AttachCyl_GetRandomPos` 0 to 2,
  `GoalHit_Activate` 0 to 2, `ExplodeGadgetBurst` 0 to 4 (4 of 4). The non-commutative ones (`VectorSub`) have one order; the helper
  takes the rows first so retail's registers come out (`TransformVector`, `TransformPoint`).

**Two more wordings, measured in wave I12Q and I12V (2026-11-13).**

- **A 16-byte default in one arm of an if/else: write both arms back into the same variable and copy it after the join.** When retail
  loads a default quad with `lq` into a general register early and moves it with `qmtc2.ni` in the branch's delay slot, with one shared
  `sqc2` after, write `if (LaneX(length) < epsilon) length = fallback; else length = ScaleByReciprocalX(vector, length); result = length;`
  with `QW fallback = g_...;` read before the vector code. GCC then emits the `lq` into a general register and the `qmtc2.ni` in the delay
  slot itself. It took `DetonateBomb` 26 to 0 and `UpdateSeqnodeVjoy` 4 to 0 (2 of 2). A `VectorFromQuad` helper (`qmtc2.ni` from a quad in
  a general register) scored 9 and 12 on the same two: the asm cannot sit in a delay slot, and in `AddSafePointOnGeom` it added an
  instruction retail does not have. It helped only `AddSphereToRenderTree` (70 to 54, a value converted once outside a loop), so it
  is not in `include/vu0inline.h`.
- **A float 0.0 that retail holds in `$f20` for the whole function (a bare `mtc1 $zero,$f20`): write a literal `0.0f` at every use and
  keep no variable.** GCC hoists the loop-invariant zero. `FloatFromWord(0)` gives `daddu` + `mtc1` + `nop`, and `float zero = 0.0f` lets
  constant propagation put `mtc1 $zero` at each call (`UpdateKeypadInput`: 50 to 44).
- **An early-clobber `vsub` (`"=&j"`) is not a helper.** It fixed the register numbers of `PloPickGuardTarget` only (7 to 4) and made
  `UpdateKeypadInput` (+7), `CarryThrow_SetState` (+13) and one `vsub` of `PsenseFindNotice` (+2) worse: retail writes a `vsub` in place
  (`vsub d,d,s`) more often than into a third register, which the early clobber rules out.

- **A shift that retail issues after the index arithmetic: `1 << (index % 32)`.** A bare `1 << islot` is ready at cycle 1 of its block, so the
  dual-issue scheduler pairs it with the earlier `movn` and puts the `sllv` ahead of the `sra` that computes the word index. Written with
  `% 32` the shift is ready only at the `sra`'s cycle, GCC still emits a plain `sllv`, and the `sra` goes first (`CobstacleFindPathzoneBox`
  2 to 0 with `QuadAnd`; `RemoveLightFromSw` has the same form). `1 << (islot & 31)` adds an `andi`; `1U << islot` turns the test into `srl`.

Other fixes that held in wave I11S: a QW local still needed after the vector op; locals declared in retail's stack order; a typed
local struct for a global field instead of `char[]` plus a cast offset; `index = 0` inside the branch and the second loop as
`if (n) do { } while`. Not yet explained: a quad retail loads with `lq` into a general register and moves with `qmtc2.ni` (three near
misses stop there); a lane retail extracts twice with two `qmfc2`, where ours keeps one copy.

## Fixes that recur in m2c drafts

From hand-shaping 31 near misses (25 matched, mostly drafts at 1 to 8 words):

- **Count the callee's arguments from retail.** A `$a0`/`$a1` left untouched before a `jal` is a passed-through `this` or argument; `$t0`/`$t1`
  set before it mean five or six arguments. A `(...)` or short prototype in a draft hides a missing leading argument (`FIsGuardInSgs(0x16)` is
  `(arg0, 0x16)`); fix the declaration before reshaping the body (about a third of the fixes).
- **64-bit tests and masks.** `if ((u64)x >> 0x3C & 1)` gets a `dsll32/dsra32` pair retail lacks: write `(int)(x >> 0x3C) & 1`, or put the
  value in an `s64` local first. A mask retail builds with `lui` or `ori` + `dsll32` is a real 64-bit constant: `~(s64)bit`, `1UL << n`,
  `0x8000L << n` (an int shift folds to another instruction sequence).
- **Parameter widths.** A `dsll32/dsra32` or `sll/sra 24` retail lacks means the parameter is `s32`/`s8`, not `s64`/`u8`; the `Si` of a mangled
  name says `s32`. A `+ 8` on a typed pointer is bytes times the element size: check retail's increment.
- **Shapes.** For a diamond that ends in `return -1`, try `c ? -1 : x` and the early return with the rare case first; `x == 0 ? a : b` against
  `x ? b : a` flips `movn`/`movz`. Two induction variables (counter plus stride offset) allocate other registers than a plain
  `for (i...)` over `base + i * stride`, or over an array of the real element type.
- **Still open** after 15 to 25 compiles each: `this`/flag in swapped saved registers (`s0`/`s1`) and the operand order of a commutative
  `and`. Neither responded to source reordering.

More fixes from the second round (22 of 29 matched):

- **A draft's `sp[N]` buffer is often too big.** Take retail's frame size, subtract the saved registers and the `$ra` slot: that is the local's real size
  (`sp[0x460]` became `sp[0x420]`, `sp[0x50]` became `sp[0x30]`). A typed struct local of that size (16 bytes for a `CRef`) gives retail's frame.
- **Hidden leading parameters.** A draft parameter named `arg2`/`arg3`, or an untouched `$a0`/`$a1` before a `jal`, is a parameter the draft lost; the
  prototype that m2c prints for the callee can be one short for the same reason. Declare real argument lists, and `void f(s8 *)` for callees that
  return nothing.
- **64-bit flag tests.** Both `(int)(x >> n) & 1` and a signed local (`s64 flags = x; if ((flags & 1) == 0)`) remove the `dsll32/dsra32` pair;
  which one matches depends on the function, so try both.
- **Loops.** A loop that returns the element on a compare or null exit: `for (;;) { e = table[i]; if (e == NULL || *e == key) return e; i = (i + 1) % N; }`
  over a typed `extern T **table`. A search loop: `while ((node = node->next) != NULL) { if (match) { ...; break; } link = &node->next; }`.
- **Still open** after this round: `this`/flags kept in a different register than retail's (`$a0` against `$a3`, `$a1` against `$a2`) and a
  delay slot that retail fills with `sd $ra` where ours picks another instruction.

From waves N2 to N4 (2026-11-05, Sonnet workers, many matches in the SDK range):

- **Sibling call: `.c` or `.cpp` decides it.** Retail's `j callee` after the frame restore (a tail call) only comes out of a C source; a C++
  source keeps `jal` plus the epilogue. Look at retail's last instruction first (`253C80` needed `.c`; `23EA30` needed `.cpp` because C turned its
  `memcpy` into a tail call retail lacks). In a `.c` file leave out `extern "C"`.
- **The element type of an extern table.** An m2c `sll 4` or a wrong scalar for a table is the element type: `extern int g_asifSoftwareRegister[]`,
  `int *g_apSndCommandBuffer[]` (`23AAC8`, `241440`, `232BB8`).
- **A missing store or argument.** A stack buffer whose slot 0 holds an argument (`int buf[4]; buf[0] = arg0;`), a callee that takes 4, 5 or 8
  arguments with constants appended (`func(a0, a1, a2, 0, -1)`), a second parameter the draft never named (`SetCmPos(char *, QW pos)`).
- **A callee that never writes `$v0` is `void`**, not `int` (`ReadVector__18CBinaryInputStreamP6VECTOR`, two matches).
- **Modify the parameter in place** (`address &= 0x0FFFFFFF; address |= 0x80000000; return address;`) where a draft used a second local.

From the third round (59 of 71 matched; most drafts held an `ldl`/`ldr`/`sdl`/`sdr` pair lifted to `asm`, which plain C replaces):

- **Unaligned 8-byte accesses are plain C.** A copy through memory or the stack is a struct of eight bytes assigned whole
  (`struct Bytes8 { char bytes[8]; } saved = *(Bytes8 *)(self + off); ...; *(Bytes8 *)(self + off) = saved;`), which also gives retail's frame size.
  A load from a read-only address into an argument register is a packed struct (`struct UL { unsigned long v; } __attribute__((packed));
  extern const UL RO_xxx;` and pass `RO_xxx.v` to a `long` parameter). Declare the symbol at the address the `ldr` uses (the lower one), not at
  the end of the `ldl` range, or the link check reports mismatches although the instructions agree. A by-value `char[8]` parameter goes through a
  stack copy instead.
- **m2c's int-shift constant chains are wrong.** `(0xBFFFFFFF << 5) | 0x1F` or `0xFFFB << 0x10 ...` shift an `int`: the compiler may fold them to
  another sequence, load with `lwu`, or drop the store as undefined. Write the 64-bit constant (`~(0x8000L << n)`, `~(1L << 35)`).
- **Float arguments.** `mtc1 $zero,$f12` or `lui` + `mtc1 $f13` before a call are `0.0f` and `1.0f` arguments, not integer zeros.
- **A callee declared with an m2c return type it does not use** (`M2C_UNK f()` for a function that returns nothing) changes the register chosen for
  constants after the call: try `void` when only a `$v0`/`$v1` choice differs.
- **Operand and statement order.** `target == items[i]` against `items[i] == target` flips a `beq`; `if (s >= 0) { if (s < 3)` keeps `bltz` and `slti`
  where `&&` gives `sltiu`; a ternary (`return e >= 0 ? base + e * 4 : 0;`) stops a second `return 0` being cross-jumped; a statement written last
  can be emitted first, so move the first-emitted store to the end of the source.
- **Typed structs for virtual-call loops.** A vtable struct (`s16 offset; fn method`) and an object struct (`vtable`, `next`) matched where an `M2C_FIELD`
  chain gave other registers; `for (node = head; node != end; node = node->next)` gives retail's bottom test.

From the fourth round (119 of 246 functions that were 1 or 2 words from retail matched; 93 of the rest are not functions):

- **Some "functions" are fragments of the split.** A chunk that is a lone `addiu $sp,$sp,N` plus a `nop`, a single store, or a stray `daddu`, with no `jr $ra`, is
  the delay slot or tail of the previous function, cut off at a wrong boundary (93 of the 2,156 unmatched functions at this point, 65 of them two instructions).
  C cannot express them: skip them at once. `scripts/matching/functions.py` marks a `func_` chunk of at most 32 bytes with no jump as status `fragment`, and the
  nonmatching export leaves it out; the bytes stay assembled from retail.
- **Hidden leading arguments and prototypes decided most of the matches again.** An untouched `$a0`/`$a1` before a `jal` is a passed-through argument (`this`);
  `$t0`/`$t1` set before it are a 5th/6th argument; `mtc1`/`lui` + `mtc1 $f12` is a float argument; `daddu $a1,$zero,$zero` with `$a0` untouched is `(arg0, 0)`.
  A callee that returns nothing is `void` (this changes which of `$v0`/`$v1` holds a constant afterwards); sometimes the reverse (`void *`) fixes a swap.
- **Pointer scaling in m2c drafts.** `s32 *p += 4` is a 16-byte step (`+= 1`), `p + 0x30` on an `s32 *` is `0xC0` bytes (cast to `char *` or write `+ 0xC`), and an
  `sll 4` where retail has `sll 2` means the element type is wrong (`extern s32 T[]`, or a typed entry struct).
- **Store and statement order.** The compiler emits the last-written store first, so rotate the source until the store retail emits first is written last. For two to
  five independent stores, generate random orders and judge them (about 60 compiles found score 0 in two functions); they are plain statement reorderings.
- **Compare shape.** `x <= 0 ? 2 : 1` and `x > 0 ? 1 : 2` give `slt/movn` and `slti/movz`; `id != x[j].id` over `x[j].id != id` flips `bnel`; `if (b < a) return -1;
  if (a < b) return 1;` replaces `!(a < b)`; `min.s`/`max.s` operand order follows how the ternary reads.
- **Link-check names.** The check knows `D_`, `B_`, `RO_`, `jtbl_` plus eight hex digits, so a float named `D_FLT_...` or `g_...` is a link mismatch even when the
  instructions agree: use `RO_<addr>`/`D_<addr>`. A symbol absent from `config/matching/symbol_addrs.txt` also scores 1 for a function whose words are right.

From the Haiku trial (8 workers, 120 functions of at most 400 bytes scoring 3 to 8 words from retail, run to the OpenThievius tier-by-size method: own output folder,
about ten compiles each, `EXACT`/`NEAR`/`SKIP` reports, only the lead lands; 67 of 120 matched, 56%):

- **The placeholder `sp[0x400]` is the commonest single error.** m2c drafts of 349 near misses carry `char sp[0x400]` as their stack area. The real size is what is left of the
  retail frame after the saved registers and `$ra` (a 0x40 frame with `sq` at 0x10/0x20/0x30 leaves `sp[0x10]`; `vprintf`'s 0x450 frame with `$ra` at 0x420 leaves `sp[0x420]`).
  `scripts/matching/fix_stack.py` tries every multiple of 0x10 below the frame size: it matched 87 of the 349 and improved 325.
- **Virtual calls:** put the vtable, the offset and the method in separate typed locals, in retail's order (offset first, then method), instead of m2c's temporary chain; it fixed a `$v0`/`$v1`
  swap in several functions. `(*arg1)++` is not `*arg1++`.
- **Float arguments:** `mtc1 $zero,$f12` and `lui`+`mtc1 $f13` before a call are two `f32` parameters (a struct literal scored 22); the float store retail puts in the `jal` delay
  slot is written last. For a float store then load, the source order of loads and stores is the asm order.
- **Return shape:** a shared epilogue (`FJobRunning`) wants one result variable; early returns (`if (x != y) return x - y;`) give retail's `beql` with the return in the delay slot; an
  inverted if/else (null test first, stores in the else) turns `bne` into `beq`.
- **Haiku's profile:** it matched the small, mechanical cases (callee arity, buffer size, float parameters, return shape) and stopped at register allocation and scheduling, as
  the Sonnet rounds did; it also refused to copy sources with pins or empty `asm` and rewrote or skipped them. Stop after two or three wordings when the only difference is
  store order, a float constant's load position or which of `$v0`/`$v1` holds a vtable pointer.

More fixes from 2026-11-20 (waves Z23 to Z27: 8 SDK-range functions and 1 game function to 0):

- **An SDK-range m2c draft is a rewrite, not a permutation.** `s64` pseudo-types, raw offsets and double-ABI drafts went to 0 in 2 to 6 runs as plain
  C modelled on the matched `src/sdk/` siblings (`__muldf3`, `pow`, `sceGsPutIMR`); the same drafts had 60 to 100 earlier runs of reordering.
  Sly 1's `PackDouble` (`work/sly1-decomp/src/lib/soft_float.c`) gave `pack_d` with one change in its denormal branch.
- **Declare the callee's real return type.** `s32 GsPutIMR(s32)` in place of `void` removed a `$v0`/`$v1` swap (`sceGsResetGraph`).
- **Store order flips with the source order.** When the compiler writes two fields in the reverse of the source, swap the two assignments
  (`handlerId = 0; handlerCookie = 0;` gave retail's 0xC then 0x8).
- **A 64-bit test through a `u64` union member** (`(word & 0xFFFF0000FFFFUL) == 0x100000001UL`) and bitfield structs for GS registers gave
  retail's registers where field-by-field compares never merged (`sceGsSetDefDBuff`).
- **Move an offset inside the inline helper** when `sw` waits on an ALU op in the join block: the compiler then splits it into both branches
  and the store sits first (`_DualPrimeVectors`, found with a sched1 dump).
- **A loop in a statement macro** (`#define RUN_LIST(list) do { ... } while (0)`, the form GCC's own constructor-list body has) is a real
  loop level in GCC 2.95: flow weights every reference by loop depth, so the allocator ranks the pointer above the index and `$s0`/`$s1` come out as
  retail's (`_RunCtorList`, 10 to 0; `globalalloc.py` showed priorities 4.09 against 5.5). Allowed only where the original plausibly had the macro.
- **Stack slots under register pressure can be spills, not a struct.** `CopyViaScratchpadDma` (74 to 0) had three slots at `0`, `4`, `8($sp)` that looked like
  a local state struct; plain locals spill there when all nine callee-saved registers are taken, and reload then gives retail's `sw a0,0(sp)` /
  `lw a2,0(sp)` and the `mtlo/madd/mflo` update (combine forms the madd while `base` is still a register). The slots follow declaration order.
  `for (i = 0; i < n; i++)` loops, not a do/while with a mid-body `index++`, gave retail's counter register (priority, `globalalloc.py`).
- **`-fmove-all-movables` for a whole file** is listed by its start address in `config/us/move_movables.txt` (`AdvanceLaserBeams`).
- **Hints for the walls** (untested levers, by class): docs/matching/wall-hints.md.
- **Walls found with the dump tools** (`sched1.py`, `globalalloc.py`): a load into an asm helper costs 1 in GCC 2.95's scheduler, so a short chain
  loses to a reload chain by 2 (`CloneStepHullGeom`, 7); allocation priority ties and last-block store priorities (`FreeSwPoxa`, `func_0023AAF0`).

## Levers from waves J1 and J2 (2026-12-18)

Measured against a control on the same source; each line names the function, the control and the result.

- **`VectorHolderFromMemory` for a `lw` then `qmtc2.ni` site** (0x20BB58, 0x1C3A08, 0x1B6DA8). `VectorHolderFromWord` scored 2, 2 and 3 on the
  same sources; the memory helper scored 0. The holder's stack slot follows its scope, so a shifted frame is fixed by declaring the other
  locals in the block that uses them (0x1B6DA8: 50 at function scope, 3 with `absorb` in `case 2`). The status rows that said no helper
  could share the address register were wrong. Each use carries `// retail: lw rX,off(rY); qmtc2.ni rX`.
- **`VectorHolderFromFloat(-1.0f).m_q` instead of a `VU_SCALE` union** (0x1B50B0, 0x18B7E8, 0x20BB58). The union's stack store aliases
  later loads in sched2. Control on 0x1B50B0: draft 12, plain `QW` 14, inline 14, holder 0.
- **A static inline store wrapper around `RefSetGameSaveValue`** (0x154A90): 41 without, 0 with. One function only: it made 0x161478
  worse (108, 144) and left 0x1242B8 at 57, so it is not a class lever.
- **`SAVEDATA::SetFloat` with the value read into a local first** (0x161478, wave K): 80, 71 with the member, 63 with the float read first, 33 with
  both blocks inline, 0 with the job pointer read from the global. Also 0x180EE8 reached 0 with `VectorHolderFromMemory` (word helper 6) once
  `copy` and `mat` were declared in the block that frees their slot.
- **Member stores through a `VECTOR *` in order** (0x1ED2D8): 27 plain, 7 as an indexed array, 0 through the pointer.
- **Wordings that moved one function each:** explicit `again = ...` in each branch (0x251CE8, 46 to 19); the global-mask path first and
  the call last (0x1A3D00, 56 to 37); a nested `if` that reads `sp[0]` early plus in-place parameter reuse (0x1BCCE0, 60 to 31); one call
  with the constants chosen per branch (0x20C2F8); a `PvStep` loop start with a named `proot` (0x2267C0).
- **Measured negative:** a `<?` min where retail has no float min or max (2 to 5, 15 to 43); about 25 loop-form, declaration-order and
  temp-local rewordings changed nothing.
- **Scorer inputs, not levers:** an unaddressed `D_FLT_*` extern counts as a differing word in every scoring. Thirteen addresses added to
  `config/matching/symbol_addrs.txt`: 0x1ED2D8 3 to 0, 0x1D19A8 22 to 10, 0x206900 26 to 24.
- **Mechanism, no wording yet** (0x206900): loop.c also hoists the life-1 constants, the threshold measured on this function is about 92,
  and retail's loop would need about 27 more insns. Twenty-four empty statements score 5 and are banned.

## The vf value of the VU0 flag, and index loops (wave M, 2026-12-18)

- **`-mvu0-use-vf0-N` needs the `vf` prefix** (config/mips/mips.c in the recon source reads the number only after it): our default
  `-mvu0-use-vf0-15` is read as 31. The 2026-11-19 note above that "NN makes no difference" measured the unprefixed form. A per-function row
  `-mvu0-use-vf0-vfN` in `config/us/function_flags.tsv` changes the loop threshold, so loop.c hoists a different set of constants in a
  different pass. Landed: `UpdateSpawnSlots` (vf2, 2 to 0) and `UpdateGuardSensor` (vf7, with the index loop below). Sweep of 292 unmatched
  drafts at vf2, vf4, vf6, vf8, vf12 against their default scores: 8 move (0x138970 39 to 26, 0x21BD18 83 to 44, 0x16EA80 18 to 16 and
  smaller ones), the rest do not change. The window is narrow (0x206900: vf6 to vf8 only) and vf1 does not compile.
- **Index loop with strength reduction on:** `for (i = 0; i < n; i++) { p = &a[i]; ... }` makes strength reduction create the pointer init
  after the hoisted constants; a do-while over a running pointer puts it before. `-fno-strength-reduce` rows break this form.
- **A flag set that is not -fmove-all-movables:** `GoalGoto_Update` (0x17D6C8) reaches 0 with the vu0 flag on and movables off (2, 2, 50, 0
  for movables/vu0 = on/off, on/on, off/off, off/on): the all-movables flag hoists every constant in pass 1 in body order, retail hoists the
  life-1 constant in the second loop pass. The other 37 movable hint rows do not move to 0 with this combination.
- **Measured negative: the memory operand first in a global comparison** (`ctx->x >= g_2c40a8` for `g_2c40a8 <= x`). loop.c counts a hoist candidate's
  life from the notes between its set and its use, so this form raises the HIGH's life from 1 to 2 and hoists it (`CMovieText_DrawGlyphs`
  0x216750, read in the recon compiler's loop.c and reload.c), but the hoisted value gets no register, reload recomputes it at the use
  and hands out `$v0` then `$a1` in rotation: the diff there stays at 2 (4 with two globals flipped). A mechanical flip of all 14
  variable-against-global comparisons in 9 near-miss drafts: 0 better, 9 same, 3 worse, 2 did not score. Comparisons with an expression or a
  call on one side were not flipped.
- **Measured negative: the vf sweep on the remaining near misses.** 181 unmatched non-blocker addresses with a best source at 1 to 30 words,
  each at the default, vf2, vf4, vf6 and vf8, with `-fmove-all-movables` on and off (1,810 compiles): no new zero. Three improve and stay
  off 0: 0x228E50 11 to 9 (vf2), 0x16EA80 16 to 14 (vf2), 0x21C888 21 to 20 (vf4). The flag helps where retail's loop threshold differs, which
  was two functions in this set of 300; do not sweep it again without a new reason.

## Callee return types and a wider option sweep (2026-12-18 to 20)

- **A callee's true return type** (a lever, not a negative). A callee declared `void` whose retail body returns a value changes the allocation
  around the call. `iSignalSema` is a syscall wrapper (`addiu v1,-0x43; syscall; jr ra`): declared `int`, 0x2418D0 goes 3 to 0 after a worker had
  stopped at 3 with every CD state word volatile (all 128 volatile combinations stay at 3). `CStackFrame_Construct` ends `move v0,s0`, it returns
  `this`: declared `void *` as matched sources already do, 0x1BD040 goes 7 to 0. Flipping every `void` callee declaration in 172 near-miss drafts
  (607 variants): 7 improve, 489 unchanged, 101 worse, 1 reaches 0. `mutate.py flip_callee_return` now also covers plain declarations and
  `void *`. Check each hit in the callee's code; the rewrite cannot tell whether it returns a value.
- **Measured negative: 26 more compiler options.** `-fforce-addr`, `-fforce-mem`, `-fno-defer-pop`, `-fcaller-saves`, `-fno-function-cse`,
  `-fthread-jumps`, `-fno-thread-jumps`, `-fno-regmove`, `-fno-expensive-optimizations`, `-fno-cse-skip-blocks`, `-fno-branch-count-reg`,
  `-freduce-all-givs`, `-fschedule-insns`, `-fno-strict-aliasing`, `-fstrict-aliasing`, `-fno-optimize-register-move`, `-fno-sched-interblock`,
  `-fno-sched-spec`, `-fsched-spec-load`, `-finline-functions`, `-fno-keep-static-consts`, `-fno-argument-alias`, `-fno-common`,
  `-fno-guess-branch-probability`, `-fno-loop-optimize`, `-fno-peephole2`, each on the best source of 179 near misses (1 to 30 words), and every
  pair of the ones that ever change a score on those at 9 words or less (3,024 compiles): no new zero. Singles improve 0x1EEE00 9 to 3
  (`-fstrict-aliasing`), 0x228E50 7 to 2 and 0x16EA80 16 to 14 (`-fforce-addr`); the permuter run under the same option does not move them.

## Wave Q levers (2026-12-21): seven near misses landed

Fifteen Opus workers, one near miss each, about 40 compiles each. Seven landed (0x190E18, 0x18E1E0, 0x1903B8, 0x20C7E0, 0x1A7050, 0x14DA08,
0x122F00). Six of the starting drafts that "scored 2 to 12" were hand-written inline asm: their scores did not count, and the real starting
points were the honest drafts under `nonmatching/` (scores 16 to 48).

- **Product rows stored as computed** (`vu0-product-rows-stored-as-computed`): four functions, 19 or 25 to 0.
- **`DotProduct(v, v)` for `SquaredLength(v)`** (`vu0-dotproduct-for-squaredlength`): two functions.
- **A global's address before a branch**: pass the global to an inline helper by pointer (0x18E1E0).
- **A product copied twice**: retail stores a row to two stack matrices before the next row's load; write two per-row assignments, not a
  by-value return (0x122F00, 0x1903B8).
- **Unread aggregate beside a scalar `QW`**: retail spills the same vector in a register and in a typed array; keep both (0x1903B8).
- **Held, each needs a ruling:** 0x22C8C0 (0 with a `sw` of lane 0 helper), 0x11E4B0 (0 with a float-typed `qmfc2` helper `LaneXInGeneralRegister`),
  0x1D6848 (0 with reference parameters: `const QW &` overloads of `VectorSub` and `DotProduct` would be the honest form). 0x1F42E0 ends at 2,
  0x1F46D8 at 6 (reload slot order), 0x13AC18 at 12, 0x17AA78 at 33, 0x186930 at 29 (a VU0 allocation tie; its `ConvertXfVec` takes
  `pxfLower->pxfParent`, not `pxfUpper`).

## Wave R levers (2026-12-21): eight near misses landed

Fifteen Opus workers; eight landed (0x155868, 0x2052E0, 0x2057E8, 0x1B20B8, 0x1A2788, 0x11BA08, 0x18A4E8, 0x1CF0A0). Again most starting drafts were inline
asm (check `check_source.py` on the start draft first). The new levers are in `config/matching/levers.tsv`; the short list:

- **`DotProduct(v, v)` for `SquaredLength(v)`**: now four hits (0x20C7E0, 0x14DA08, 0x155868, 0x221408). A sweep of the near-miss drafts that use SquaredLength found one more
  zero (0x221408, a permanent VU blocker row: not landed) and no regression; most of the pool is old asm drafts the sweep skips.
- **Holder temporary inside the call expression**, **one clamp variable for an if/else-if pair**, **a different lane helper per read of one QW**, **a product written through an
  out pointer** (sched1 keeps source order), **`case 0: break;` written out** in a switch, **store order by last use of the constant register** in a switch.
- **A second pseudo merged away by gcse** (0x11F088, 29): retail stores a VU result and loads it back with a frame 16 bytes larger; `.cse` and `.gcse` dumps (`-ds -dG`)
  show the copy propagation, `dump_tool alloc` does not. `-fno-gcse` is only a diagnostic (28). No natural wording found.
- **sched1, not the allocator, can cause a vf swap** (0x202378): replay with `sched1.py --prio <store uid>=N --order` before trying more wordings.
- **A named return value** (`return __ret`) matters: 0x11BA08 scores 0 returning `MATRIX3Q` by value and 3 through an out pointer; the whole file's declaration and its one caller
  moved to the by-value form.
- **Not landed**: 0x1F46D8 (6), 0x1E8008 (7), 0x195A00 (2 honest, 0 steered), 0x1CBBA8 (6), 0x187768 (15), 0x17B1A8 (25), 0x11F088 (29), 0x202378 (60).

## Spelling of a global's name: measured, no gain (2026-12-22)

One counterexample since (2026-12-26): PAL's `TitleMenu_OpenLanguageMenu` goes from 4 to 0 by the name of `g_apauseitemLanguage`, allowed for that
symbol only ([exceptions.md](../contributing/exceptions.md)).

gcse hashes a `SYMBOL_REF` by the characters of its name (`gcse.c` `hash_expr_1`,
`source:recon-compiler gcse.c`), and the bucket order numbers the pseudos it makes, so renaming a global can
swap two registers. sly1-decomp met this in its build with readable names (`source:sly1-decomp` commit
`f41a079b`). Measured here by renaming one `g_`, `D_` or `B_` symbol at a time, link check off, 12
suffixes each:

| Set | Functions | Bytes changed by a rename | Score improved |
| :--- | ---: | ---: | ---: |
| matched control (sample) | 80 | 0 | - |
| unmatched with two or more such symbols | 163 | 1 | 0 |

The one sensitive function, `UpdateVehicle` (0x1D19A8), got 1,800 random spellings over its symbols: each
scored 10 (as now) or 26. Do not try renames on a tie wall.


## Wave R1 (2026-12-24)

Each was measured on one function; treat as a lead until a second one confirms it.

- **Address members typed as pointers, not integers.** Integer stores then stop depending on them and sched2 orders the address loads like retail (0x236A60: 0 with `void *`, 28 with `s32`).
- **`T *const` on a pointer parameter that is spilled.** Reloads move past stores or are reused (0x13E818: 33 to 0, type and mangled name unchanged).
- **Write the result to its destination, then update it in place** (`out->q = Blend(...); out->q = VectorScaleX(out->q, s);`): changes which stack stores sink (0x117308: 4 to 0).
- **A wrong reload register can be caused far away.** Reload rotates one set of spill registers across the function; look for another expression that needs one more reload (0x14A4D0: 6 to 0).
- **Ties made by instructions that later vanish.** Lives come from flow, and spill-slot order follows the GCSE hash bucket count, both set by the instruction count before GCSE (0x1E8378: 33 to 0).
- **Inline asm in a loop condition blocks loop rotation** (`duplicate_loop_exit_test`, source:recon-compiler jump.c): write `if (!test) do ... while (!test);` (strncmp, not yet matched).

## Wave R2 (2026-12-25)

Each measured on one function.

- **`-fexceptions` for the exception runtime.** `cygnus_merge_blocks` returns early with it, so the `__builtin_eh_return` stub stays put (0x23EE78: 8 to 0).
- **The include path is part of the hash.** GCSE hashes an asm operand's file name, so the `-I` spelling can move a score (0x1D3450: 8 with `<root>/include`, 0 with `include` or `<root>/data/matching/include`).
- **An unexplained 16-byte frame gap in a function that walks a DL:** `CListWalk`, all walks declared together (0x197F98: 124 to 0).
- **By-value `VectorHolder` operations inside a loop** and one shared loop counter (0x1D3450).
- **A constant set in another block and used once** is moved by local-alloc to just before its use, changing register sharing and store order (0x15A2C0, source:recon-compiler local-alloc.c).

## Wave R3 (2026-12-25)

- **An assignment repeated at the end of both arms, written once after the join** (`0x2206C8`, control: the old draft at 4). The call becomes
  the last instruction of the block, which gives an earlier store one more dependent in sched2.
- **Holder copies on call arguments** (`0x18F958`). `HolderOf` and `ScaleHolder` copies add instructions that later vanish; this can push a
  loop over the pass's limit so that a one-use stride constant is no longer hoisted in the first loop pass, which reorders the givs.
  Read `Loop from ... N real insns` and `not desirable` in the `-dL` dump.
- **Brace initialisers** (`0x15A2C0`, not landed). A union member that starts at a field makes g++ emit a CLOBBER that splits the stores
  into scheduling groups (docs/toolchain/stack-reload-allocation.md section 4).
