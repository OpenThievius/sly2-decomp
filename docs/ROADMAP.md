# Roadmap

The one plan: where the project stands, what "100%" means, and the next steps in order. Live numbers:
[bytematch.dev](https://bytematch.dev/Blightwidow/sly2-decomp) and the README table. How each step was done and what was measured on
the way is in [ROADMAP_HISTORY.md](ROADMAP_HISTORY.md) (the former `ROADMAP.md` and `PATH_TO_100.md`, kept verbatim). The rules are in
AGENTS.md; the matching procedure in [AGENT_WORKFLOW.md](AGENT_WORKFLOW.md); what a port needs in [PORTING.md](PORTING.md).

Preservation is the priority. What helps a later port is additive (headers, typedefs, asserts, metadata, notes) and never changes
matched bytes or what counts as matched ([PRESERVATION_AND_PORT.md](PRESERVATION_AND_PORT.md) "The rule").

## Where we are (2026-12-06)

From `progress/us/report.json`, `progress/eu/report.json` and `progress/us/blockers.json` on `main` plus the open branch
`feat/function-registry` (`eb2cfb04`), and `config/`. Numbers move; re-measure before each step.

- **Code: 77.11%** (962,260 of 1,247,972 bytes), 5,852 of 6,306 functions (92.8%), 279 of 434 units complete. The 524 permanent blockers
  (`config/us/blockers.tsv`: 193 VU0, 164 remnants, 167 system; 154,524 bytes) stay original assembly and are left out of the totals. The
  percentage fell from 77.83% on 2026-11-29 because the denominator grew (1,214,700 to 1,247,972 bytes: functions that stopped counting
  as blockers entered it as to-do, the MMI and `$gp` inline kinds), not because matches were lost.
- **Work queue:** 192 open drafts (`scripts/matching/status.py open`); 196 rows in `config/matching/function_status.tsv`, the measured
  walls, not attempted again without an unlocking finding. Waves D1 to D6 landed since the last update (D6: 7 matches, #123).
  Since 2026-12-01 one generated registry holds the per-function state (`scripts/matching/status.py show|open|due|check`).
- **Data: 98.24% of the data C can define** (489,983 of 498,740 bytes). The other 512,992 bytes are not data a C global can define and are
  left out of the totals, as the permanent blockers are (`config/us/original_data.tsv`, `progress/us/original_data.json`, shown in the
  README): the `.irx` IOP modules (474,176), the `.vutext` VU microprograms (34,112) and three blobs of R5900 code the SDK copies into
  kernel memory (4,704). Sly 1 counts such data as matched instead; leaving it out is this project's choice (2026-11-28).
- **PAL: 74.85%** (934,152 bytes), 5,769 functions.
- **Whole files:** 199 of 209 proved (item 2; not re-measured on 2026-12-06).

## What "100%" means

| Target | Meaning | State |
| :--- | :--- | :--- |
| A. C-expressible code | every function outside the blockers scores 0 and `make elf` passes | 77.11% |
| B. Whole image | `make elf` reproduces retail byte for byte | holds (a gate, not work) |
| C. Data | data defined from C where a reader shows its type | 98.24% of the doable data |
| D. Source shape | one definition per type, real classes and virtuals, files as retail had them | items 1, 2, 7 |

Exact C of all code (blockers counted back in) tops out near 83%. The expected ceiling of A is in the 90s, not 100%: what stays is
measured walls, each with one line of semantics.

## Done

- The executable splits and rebuilds byte for byte from assembly plus the matched C (`make elf`); PAL is checked against the same C
  (`make pal`).
- One assembler for all game code: SN's `ps2eeas` with its short-loop constant changed from 6 to 5 (2026-11-05,
  [build/assembler.md](build/assembler.md)). The SDK range builds with Sony's gcc 2.9 (`config/us/sony_gcc29.txt`, libm with 991111-01).
  Per-function exceptions are documented in [contributing/exceptions.md](contributing/exceptions.md).
- Permanent blockers flagged (`make blockers`), remnants included (2026-11-09). Framed functions with at most 10% VU0, MMI and system
  instructions are an inline kind, counted as to-do and matched with the shared helpers of `include/ps2inline.h` and
  `include/vu0inline.h` (2026-11-11, cutoff 10% since 2026-11-12). So is a small VU0 function whose arithmetic every shared helper emits
  (2026-11-29: 100 instructions, 200 after waves c14 and c15; docs/build/inline-asm-helpers.md).
- Shared types in `include/`: fixed-width typedefs, `LO`/`SO`/`SLOTSO` as real C++ classes with virtuals, `SW`, `DL`, `XF`, `CRef`,
  `ALLOCREQ`, the player classes, `STEPGUARD`, `GOAL`, `CLONESET`, `TIMEDCALL`, `PHYS`.
- Whole files from the constructor list: 199 of 209 build whole; the whole file is the only record of its functions.
- Data from C: typed `.data` and `.rodata` groups, tables typed by hand from their readers.
- SDK range drafting complete apart from measured walls (path-to-100 stage 5); 14 SDK functions still have no draft.
- CI is sly1-decomp's (`checks`, `progress`); commit messages and cleanup rules are checked locally (`make commits`, `make cleanup`).

## Next

Order: shared types first (item 1), because every match landed on padded local structs adds to the later cost; then one source layout
(item 2) and the data build side (item 3); then the port-facing items (4, 7). Matching (item 5) runs only on a measured lever, not as
waves. Item numbers are stable: tools and docs cite them.

1. **Shared types** (Complete for the shared headers; the long tail of per-file gaps is the next item's). One definition per class in `include/`, typed from what retail's code does, field names keeping
   their `source:`. A field enters a header when a method of the class reads it, or two readers agree. Editing `include/` changes
   the scorer fingerprint: do it between waves. Measure: `python3 scripts/check_cleanup.py --all`. Baseline 2026-11-21 (lines in
   `src/`): 324 local copies of shared types, 4,561 padding members, 1,557 cast offsets, 708 `(char *)p + offset`, 402 hand-written
   vtable calls, 4,463 m2c macros, 614 bare `long`. 2026-11-22, after the class waves (CRef, STEPGUARD, SO/LO/BASIC, PO/JT/MURRAY/XF,
   SW/SLOTHEAP/STEP/GOAL/BENTLEY) and the closing pass (CRef's frame "wall" was typing: a binding's vector is a `VECTOR`,
   a struct GCC 2.95 places at its declaration, not a `QW`; misnamed local types renamed, subclasses derived from the shared type,
   one-reader fields on a guessed class through local views; 0x167310 is GLOBSET's constructor, not CRef's): 3, 4,287, 1,534, 699,
   362, 4,407, 571. The 3 left are by ruling or measurement: `RefOpMatrixLookAt` and `RefOpMatrixTiltUpright` (only with SetTag
   wrappers, refused), `RefOpIsMember` (needs a CRef default constructor storing -1, which breaks 328 matched functions). 2026-11-22,
   after the module waves (every module typed from the shared headers, PR #75): 3 local copies, 3,149 padding members, 725 cast
   offsets, 248 `(char *)p + offset`, 172 hand-written vtable calls, 7 m2c macros, 543 bare `long` (m2c 4,362 -> 7). The last 7
   went next (`SetEpselHint`: only the `hint` field needs casts, `tHint` typed scores 0; `FClipEdgeToPathzone` passes its other
   three arguments through): 0 m2c macros, 3,148 padding, 727 cast offsets, 250 char offsets; then one CM and CPLCY in `cm.h` for the camera manager's file (cm.h had `acplcy[2]` at 0x450, which is the look policy, K30CAM sits at 0x520): 3,038 padding, 704 cast offsets, 230 char offsets; the policy classes derive from CPLCY, one `CPP` enum and `include/rgba.h`: 3,036 padding. Next: cast offsets, vtable calls,
   padding and char offsets module by module.
   Waves c5 and c6 (2026-11-25, PRs #79 and the one after it): padding 3,036 -> 0 (897 sources, `u8 unknown_0xOFF[n]` gaps: honest, not yet typed members), bare `long` -> `s64`/`u64`, cast offsets 29 -> 9, char offsets 9 -> 1, vtable calls 30 -> 15, m2c 0, 3 local copies. What is left is closed by ruling or measurement: 3 cast stores and 1 char store where a typed member moved registers (`SetBtnButtons`, `GoalGoto_Init`, `GoalHit_Update`) plus address arithmetic in `fun_00217298`; 15 vtable calls on tables or classes without a header (ACT-style pointer-and-delta tables, classes 35-37, JT `SetMode`, a pointer-to-member in `ZapContinue`, a C source); 22 bare `long` lines (19 in `FillShaders`, whose own `QW` clashes with `types.h`, 3 are the word in comments and a string); the 3 local copies above. New: `include/expl.h` (EXPLSO, EXPL, EXPLO, EXPLS from retail's class table 30-33); `act.h` holds the pointer-and-delta idiom in three static inline helpers (relocated, not removed). The count that still matters is the ~2,000 `unknown_0x...` gaps: typing them as members of SO, ALO, JT, GOAL and the rest is the next wave.
   Wave c7 (2026-11-26, PR #81): that wave, on the 182 files with three or more gaps (`src/sdk` left out). 168 sources use shared classes where size, vtable and readers agree, and typed members only where a method of the class or two readers agree; 24 shared headers changed and 9 new (`bspzone`, `dzg`, `fade`, `guardspawner`, `link`, `lsg`, `ropesim`, `saa`, `vehiclegun`). `unknown_0x` gaps in `src/`: 1,917 -> 1,288 (those files: 1,066 -> 430). `laser.h` SIDE settled from the asm (`pgeom` 0, `plo` 8, `pso` 0xC). Gaps that stay have one reader or no shared class; guessed one-reader fields went to local views. Left: about 860 gaps in files with one or two gaps plus `src/sdk`; a shared `xp.h` (about ten local `XP` copies); the `lo.h` Slot20 signature, `CAMOBJ` fov (0x130 against 0x11C), `STEP` 0x208 (holds an `MQ *`), `POXA` 0x68 against `OXA::own`, `CFileLocation::Set` (stores slot before hash; local copies kept).
   Wave c8 (2026-11-27, PR #82): five shared classes, one Opus worker each, instead of module waves. `xp.h` (one `XP` of 0xC0 bytes and its `XPD` side, 15 local copies, 22 sources), `OX` in `oxa.h` (the 0x14-byte contact node, `POXA` is `OXA`; 11 sources), STEPGUARD members (33 sources, `ZONEGUARD`, `GUARDDAMAGE`, `FALLCHECK` reconciled), JT and SLY members (15 sources, `pjtcsinfo` is an `LO *`) and SW from `Sw_Construct` (17 sources: slot heaps and lists typed, `SW::state` at 0x150 was a `WIPE` field, `SWNODE` is the `OXA` record). 98 sources, 18 mangled names changed; gates each time: clean `make elf` PASS, `rejudge` only the 3 known, `make unit`, objdiff, PAL and readme unchanged. `GoalHit_Update` showed a pointer local that only stopped a clock load from hoisting: retail has no such register, so the lever is the `CLOCK` struct (`g_2dded0.t`). Left: about 1,227 gap lines in `src/`; ACT `vec20` as a `VECTOR`, STEP 0x208, SO slot signatures, SAVEVARS (0x3A18, about ten disagreeing local copies), `HITFXDEF`, a run-blend part type, `CARRYTHROW` embedded in JT, the JMP part, about 100 sources that reach SW members through separate globals, the `OXA` link gaps as `DLE` members.
   Wave c10 (2026-11-28, PR #83): the shared headers closed, one Opus worker per class, run one after another (a header edit moves the scorer fingerprint). `jt.h` (82 members: the JMP, ATTACH, CARRYPART, JTZAP, BINOC, JTPIPE and CARRYTHROW parts laid flat), `sly.h` (27, from `PostSlyLoad`), `stepguard.h` (about 14), `sw.h` (5), `murray.h` (8 and its carry part), `bentley.h` (the property table of `LoadBentleyFromBrx` gave the second reader; `BLENDENTRY`, `LOOKRIG`), `step.h` (8 and an embedded `GOALSTACK`, new `goalstack.h`), `so.h` (bytes 0x80-0xCF are an embedded `GLOBSET`), `act.h`, `cm.h` (the frustum), `lo.h`, `slotso.h`, `po.h` (`MAGNET` is 0x10 bytes), `goal.h` (`GOALLINK` folded into `GOAL`), `oxa.h` (the links are `DLE` members); `alo.h` has no reader that proves a gap (every "Alo" function takes an `SO *`). A gap now stays only where no matched source, no unmatched draft, no Ghidra export and no retail load or store reads it, or where readers disagree on the type (0x490, 0x4D4, 0xF38, 0xF5C in JT; 0x1514 in SLY; 0x1818 in BENTLEY). About thirty local views of these classes are gone; `check_cleanup --all`: padding 12 -> 0 (new matches had added them), bare `long` 25 -> 20 (19 in `FillShaders`, where `types.h`'s `QW` typedef clashes with its `struct QW`). Gates each commit: clean `make elf` (after `rm -rf build/units`: the build tracks only `sly2.h` and `m2c_macros.h` as header dependencies) PASS, full `rejudge` only the 3 known, `make unit`, `check_cleanup`. Left: `unknown_0x` gaps in `src/` 1,230 -> 1,208 lines (about 670 files, most of them single-reader or unread words); SAVEVARS (0x3A18: each source declares its own); `HITFXDEF` at SW 0x4020-0x4038 (readers disagree on 0x4020-0x402C); ACT1 vs `LOOKATGOAL`; `BLENDENTRY` name shared with a local struct in `FillBlAmrsg_file.cpp`; GLOBSET's real size (0x50-0x5F).
2. **Whole files** (In Progress). Left: `po_screen_210eb0`, `SyncVBlank_file`, `StartupJmt_file`, `PloFindSpawn_file` (one callee or
   global written with several types), `QueueSwCallback_file` and `PsoHitTestLineObjects_file` (compile to another size), and four
   files with per-function flag lists. Then the 826 low-confidence cuts inside a span, checked as item 3's first stage.
3. **Data from C** (In Progress). A global is defined in C only where its initial value reproduces retail's bytes at its address,
   typed (`// data-ok: typed from <reader>` for a word array over 64 elements). 2026-11-28: the 128 KB pixels of a static bitmap
   (`D_0027A790`) are 0x2000 `QUADWORD`s from `BMP::cqw` (`include/quadword.h`: the GS upload reads pixels in quadwords), as is the 32 KB
   table `D_0029A8D0` the generator had typed as 8,192 pointers; the gadget table is `GADGETDEF[0x2B]`; 20 rodata groups holding g++ 2.95
   pointer-to-member constants prove as `PMF` (`include/pmf.h`); the SDK group at 0x2C8358 proves. Later on 2026-11-28: 22 generated
   rodata files that newer matches' literals overlapped were regenerated around them, the zeroed buffer `D_002C6858` is defined `= {0}`
   (ruled that day), the word tails after the CRC table and the message table are 22 `MOVIE` records and a font (`FONTF`, `GLYPH[163]`).
   Data went 33.99% -> 97.76% of the
   doable data (the denominator dropped the data no C global can define, see "Where we are"). Left: 151 jump tables of unmatched
   functions (they follow their functions), the 128 vtables (36 files, 70 KB) typed half-way as `void *` pairs (an array of `PMF`-shaped
   entries), `D_002BBB90` (508 pointers that are 12-byte `{fn, count, hasRest}` records), `D_002C36A0` (pairs, `SjisRange`),
   `D_002C5EF8` (TLB entries) and `D_002C60C0` (an `.eh_frame` table: close to a dump, no reader by label), `.bss`, and the list of
   defined globals feeding the report per global, as sly1-decomp does. Typed with the shared headers, not new per-file structs.
4. **Port-facing metadata, no code change** (In Progress). Depends on 1. 2026-11-29, from the porting team's host compile: `config/us/calls.tsv` (`make callgraph`), `config/us/host_syntax.tsv` (`make host-syntax`), `make host-headers` in `make check`, the `sizeof` pad of `SRC_DAMAGE` fixed, one shared `Sqrt` ([PORTING.md](PORTING.md) "What this repository gives a port"). Details and reasons in [PORTING.md](PORTING.md).
   - A layer column in `src/MANIFEST.tsv` and the registry: game logic, engine, platform (SDK range, GS, VIF and DMA, IOP, memory card,
     pad, VU microcode). The Sly 1 port keeps this list by hand (`libraries.tsv`). Done 2026-12-06: `layer` column (platform, engine, game) from the module, `scripts/layers.py`; approximate.
   - Exports in sly1-decomp's schema, so the OpenThievius port tooling reads them unchanged: `config/us/functions.tsv`, the defined
     globals (`c_data.tsv`), symbols, the class tree, vtable layouts and struct offsets generated from the headers.
   - The addresses of every table of function pointers in data (vtables, callback and Splice binding tables): a port that maps
     retail's data must rewrite them. Done 2026-12-06: `config/us/pointer_tables.tsv` (`make pointer-tables`), 545 tables, 10,783
     entries, measured from the bytes.
   - One line of semantics per blocker and per shared inline helper, PS2 FPU behaviour noted where results depend on it.
5. **Matching on a measured lever only** (In Progress, procedure: [AGENT_WORKFLOW.md](AGENT_WORKFLOW.md)). Waves yield about 20
   bytes per claimed function; what moved the number was systematic unlocks (loop5, `-fmove-all-movables`, `function_flags.tsv`,
   the shared helpers). Group the drafts by wall class (`classify_diffs.py`), measure one lever per class against a control, land
   it, `rejudge.py` the affected drafts, and run a wave only on a class where a lever just landed. Check `walls.tsv` and
   `work/matching/runs.log` before any wave. Open threads from the path-to-100 stages:
   - Near misses: `StartLoadingLogo` (9, a high-part register tie), `powf` and the libm drafts.
   - 2026-11-27: Sly 1's compiler notes gave one lever (the delay-slot rule for the SDK range, `scripts/build/delay_slots.py`: 3 matches, the old `toolchain` walls on it removed) and one class of mistake (a wrong or steering prototype recorded as a tie: 0x214100 matched, three other recorded scores corrected). `tsearch.py` and `sitesearch.py` now search near misses with rewrites that keep the meaning; the unwalled pool is small (27 searchable) and the tie walls did not move. Next only on a measured lever.
   - Inline kind: `RenderGlobsetTree` (328, its `vcallms` and `cfc2.i` still inline asm), `func_001B8D30` (9), `func_001CC2E8` (landed 2026-11-29 with `DotProductXy`), `UpdateVehicle` (43), `UpdateGuardSensor` (26), `RefOpMult` (33).
   - 2026-11-29, the VU class and helper-covered waves (c12 to c15, PR #86): 47 matches (6 + 29 + 12) with shared helpers and no new asm, 40 of 58 functions of the helper-covered pilot and waves c14 and c15 at 0. Levers: `LaneXMoved`, `VectorHolderFromFloat` and `VectorHolderFromWord`, `PlaneDistance` with `VU_VECTOR` temporaries, plain `QW` returns, rows through a `MATRIX3Q` base pointer, one fresh holder per use, the `if (cond) { return } return` arm form, `VectorFromQuad`; the list with scores is in [IDEAS.md](IDEAS.md). Open: 31 near misses with wall rows (three at 2 words; `0x20BB58` and `0x1C3A08` share a register-sharing class a tied-input helper might close), `0x118D08` (scores 0, its whole file cannot pad 16-aligned objects). The helper-covered cap is 200 instructions pending the maintainer's ruling (#86); wave c16 takes the 32 functions it added.
   - Tail: `FireExplsExplso` (0x15C690) has no draft. What is left after that is a permanent wall: one line of semantics in
     `walls.tsv`, never equivalent C.
6. **Inline kind** (Complete, 2026-11-11; cutoff 10% since 2026-11-12; helper-covered VU functions up to 200 instructions since 2026-11-29, 366 functions, 230,872 bytes). Matching what is left is item 5.
7. **Host-portable source, same bytes** (Not Started). Each change keeps `make elf` byte for byte and every score at 0; a port then
   swaps a header instead of patching game files. The Sly 1 port patches each of these by regex over sly1-decomp's text
   ([PORTING.md](PORTING.md) "What the Sly 1 port patches"). Counts are a rough grep over `src/` and `include/` on 2026-11-21.
   - **One prototype per function.** 94 names are declared with different argument counts in different units, and about 295 more
     only as `()` in C sources. Declarations move to shared headers; `make cleanup` reports a conflict in added code.
   - **No non-void function falling off its end.** A report from the host check below (`-Wreturn-type`); on the EE the caller reads
     whatever `$v0` held, on a host it is undefined.
   - **Named forms for EE-only idioms**, where the bytes stay identical: uncached and scratchpad addresses (`| 0x20000000`,
     `0x70000000`: 44 lines in 34 files) behind one macro; GCC 2.95's `>?` and `<?` (8 lines) and named return values (1) behind
     helpers; varargs that step 8-byte EE slots (3 files).
   - **Aligned vector globals** typed `QW` or `VECTOR` rather than `f32[4]`, so a host linker keeps their 16-byte alignment (the
     tie-break rule already prefers the type).
   - **Bare `long`** (done 2026-11-25: `s64`/`u64`; 22 lines left, 19 in `FillShaders`): `s32` where retail's code uses 32 bits.
   - **Members instead of raw offsets.** 1,594 reads at a raw offset in 465 files, 386 of them pointer reads (sly1-decomp: 269 and
     32). Under native 64-bit pointers (PORTING.md route A) every type takes the host's layout, so these, not the layouts, are the
     cost; it also settles `virtual` (55 files rely on gcc 2.95's vtable layout, which even a modern 32-bit compiler does not keep).
   - **An integer type for addresses** (In Progress): `sptr`/`uptr` in `include/types.h` since 2026-11-21, as sly1-decomp has,
     for the places where a pointer type would change retail's code. 285 casts of a pointer to a 32-bit integer in 167 files now
     use them (same types, `make elf` PASS, reports unchanged); with a port's 64-bit `sptr`/`uptr` the x86-64-only pointer-to-integer
     casts fall from 278 to 1 (`CloseFrame`, whose local `QW` clashes with `types.h`). Next: the integer fields and locals those
     values land in (214 x86-64 truncations with the 64-bit typedefs), and the 218 integer-to-pointer casts.
   - **A host syntax check that reports, never gates**: `clang -fsyntax-only` for i386 and x86-64 over `src/` with a shim header,
     writing a warnings report. Moved forward from "when a port starts": it measures the items above. First measurement
     (2026-11-21, [PORTING.md](PORTING.md) "Measured"): 278 pointer-to-integer and 224 integer-to-pointer casts only on x86-64.

## Cross-cutting

- `make pal` after each land; commit `config/eu/` and `progress/eu/report.json`. A function that no longer reproduces PAL is a finding.
- Before committing: `make check`, `make elf`, `make objdiff`, `make readme`. Run `make` with `PROGRESS=0`.
- Reservations: one comment per contributor on the coordination issue, at most 500 unfinished functions.
- Costs: `python3 scripts/cost_report.py` after each large step; append a dated row to `docs/costs.md`.

## When a port starts

- Reference C for functions that stay assembly, labelled "behaviour, not original", lives in the port's repository (or a
  `reference/` folder here), never in `src/` or the reports. An equivalence harness, if built, is optional tooling.
- The port's own work, platforms and the hand-off between the two repositories: [PORTING.md](PORTING.md).

## Not goals

The renderer, the audio engine, a platform layer and the port itself live in other projects. "Behaviourally equivalent" C is not a
match and does not go in `src/` or the reports.

## Unresolved questions

- Which "100%" is the headline: the report's matched code, every function with a draft scoring 0, or image bytes (already true)?
- Does the prototype check gate added code in `make cleanup`, or only report?
- Exports: sly1-decomp's schema exactly, or ours with an adapter in the port?
- Who writes the semantics lines for the 812 blockers: workers as they meet them, or one pass?
