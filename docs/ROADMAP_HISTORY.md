# Roadmap history

The detailed record that `ROADMAP.md` and `PATH_TO_100.md` carried until 2026-11-21, kept verbatim. [ROADMAP.md](ROADMAP.md) is the
current plan; read this for how a step was done and what was measured on the way. Numbers here are as of their dates.

## From ROADMAP.md (as of 2026-11-21)

What is done and what comes next. Live numbers: [bytematch.dev](https://bytematch.dev/Blightwidow/sly2-decomp) and the README table.

### Done

- The executable splits and rebuilds byte for byte from assembly plus the matched C (`make elf`).
- The assembler is SN's `ps2eeas` with its short-loop constant changed from 6 to 5, one for all game code (2026-11-05, [build/assembler.md](build/assembler.md) "Short loops"); no inline asm in matched code apart from the shared `Sqrt` helper. The only per-function compile lists are documented exceptions ([contributing/exceptions.md](contributing/exceptions.md)): the SDK range's Sony compiler (`config/us/sony_gcc29.txt`) and `-fmove-all-movables` (`config/us/move_movables.txt`, 2026-11-08); steering helpers carry `// steer-ok:`.
- Matched C: 5,515 of 6,061 functions (2026-11-13, `progress/us/report.json`; PAL 5,416); every other function is built from its original assembly, and
  the best compiling draft of each is in `nonmatching/`. The 6,061 leave out the 765 permanent blockers. The count was 6,192 on 2026-11-08, when the
  report counted every function and the blockers as finished.
- NTSC-U code reached 80% on 2026-11-08 (80.10%, blockers counted as finished; PAL 78.64%). Rulings since then (remnants, the inline kind, the 10% cutoff)
  moved the denominator, so the headline is now the exact figure below, not that 80%.
- VU0, MMI, COP0 and hand-written functions, and since 2026-11-09 the remnants that are not functions, are flagged as permanent blockers (`config/us/blockers.tsv`): 765 functions, 238,272 bytes (419 VU0, 183 system, 163 remnant). The report leaves them out of its totals ([build/vu0-mmi.md](build/vu0-mmi.md)).
- PAL is checked against the same C (`make pal`); US is the reference.
- CI is sly1-decomp's: `checks` (unit tests, repository check for game data and licence headers, byte-compile) and `progress`
  (objdiff reports for ByteMatch). Commit messages and the cleanup rules are checked locally (`make commits`, `make cleanup`).

### What is left (2026-11-13)

Numbers from `progress/us/report.json` and `progress/eu/report.json` (after PR #55), `scripts/list_functions.py` and `config/us/`. There are three
separate "100%"s:

- **Code, 69.63%** (810,660 of 1,164,216 bytes; PAL 67.20%). The report leaves the 765 permanent blockers (238,272 bytes) out of the totals, so
  this is the share of everything C can express. With the blockers counted as finished, as the 80% line of 2026-11-08 did, it is 74.79% (PAL 72.77%).
  The fall from 80.25% on 2026-11-09 is the rulings, not lost work: inline functions stopped counting as finished (2026-11-11, item 6, 80.25% to 74.42%)
  and the cutoff went to 10% (2026-11-12, #51: 144 more functions, 70.62% to 68.05%). Matching has since moved it from 68.05% to 69.63% (#54, #55).
  - 502 functions, 344,784 bytes, are in the work queues (`list_functions.py`; the report counts 546 unmatched). Their drafts in `nonmatching/`:
    102 within 16 words of retail, 157 at 17 to 64, 194 above 64; 49 have no draft (49,576 bytes, 20 of them SDK).
  - 133 of them (133,272 bytes, 11.45% of code) are inline functions: compiled C that needs the shared helpers of `include/ps2inline.h` and
    `include/vu0inline.h`. 86 of the 219 listed are matched. The largest VU0 functions and near misses that stop on GCC internals are what is left.
  - 116 are SDK range (65,104 bytes; libm and libc giants, Sony gcc 2.9). The range is not a reorder-mode or other Sony build
    ([build/compiler-identification.md](build/compiler-identification.md), 2026-11-08 and 2026-11-09): what is left there is drafting, not toolchain.
  - Opus matched about 1 in 8 far near misses at about 70k tokens each (2026-11-09 measure, not repeated). What moved the number was systematic unlocks
    (the loop5 assembler patch, +22 KB; `-fmove-all-movables`; per-function flags in `config/us/function_flags.tsv`, #55; the shared helpers; RTL-dump work on register-only
    misses), not worker waves (about 20 bytes per claimed function). Look for the next lever before spending a wave.
  - Six integer near misses had no known lever on 2026-11-09: 0x1733C8, 0x1C9058, 0x120548, 0x218748, 0x1A5D98, 0x13FAD0 (0x1C9058 now has a flag row).
  - `make land` of one function takes about 16 s (was about 215 s, #54).
- **Data, 33.92%** (343,213 of 1,011,732 bytes; 20.36% on 2026-11-09): ceiling 49% of data (item 3); the irx and vutext regions are not game C. What is
  left needs types from readers (item 3 "Left"), not matching.
- **Exact C of all code, 57.8%** (matched bytes over code with the blockers back in): the 765 permanent blockers stay original assembly, so exact C
  tops out near 83% of code.
- **PAL, 67.20%** against US 69.63%: 99 functions (5,416 against 5,515) do not reproduce PAL from the same C. Close it with `make pal` after each land.
- **Whole files:** 199 of 209 proved (1,847 functions, 2026-11-13; item 2).

- **Source form:** the matched C reproduces retail's bytes but not yet the original's shape. Measured 2026-11-09, not repeated since the shared
  classes landed: `include/sly2.h` is 12 lines; 1,696 files size their structs with padding; 401 struct names have different bodies in different
  files (`VT` 131, `SO` 65). [PRESERVATION_AND_PORT.md](PRESERVATION_AND_PORT.md). Shared since: the typedefs, `LO`/`SO`, `SW`, `DL`, `XF`, `CRef`,
  `ALLOCREQ`, the player classes, `STEPGUARD` and `GOAL` (item 1).

Order (2026-11-09, [PRESERVATION_AND_PORT.md](PRESERVATION_AND_PORT.md)): shared types first (item 1), because every match landed on
padded local structs adds to the later cost; then one source layout (item 2) and the data build side (item 3); then the port-facing
metadata (item 4). Matching (item 5) runs only on a measured lever, not as waves: what this project adds is the whole-image proof and
the source's shape, not the last points of the headline ([PRESERVATION_AND_PORT.md](PRESERVATION_AND_PORT.md) "Levers measured").
PAL after each land.

### Next

Preservation is the priority; what helps a later port is additive (headers, typedefs, asserts, metadata, notes) and never changes
matched bytes or what counts as matched ([PRESERVATION_AND_PORT.md](PRESERVATION_AND_PORT.md) "The rule").

1. **Shared types.** One definition per class in `include/`, typed from what retail's code does, field names keeping their `source:`.
   - Done 2026-11-09: fixed-width typedefs in `include/types.h` (`s8`..`s128`, `u8`..`u128`, `f32`, `f64`, `QW`), included by
     `sly2.h` and `m2c_macros.h`; 815 sources (808 per-function, 7 whole files) dropped their own copies. `s64` is `long`: with SN's
     ee-gcc `sizeof(long)` is 8 and `sizeof(long long)` 16, and `long long` arithmetic fails ("unsupported wide integer operation");
     none of the 252 sources that declared `s64` as `long long` used it. `make elf` byte for byte, objdiff report unchanged.
     `make cleanup` fails on a new local fixed-width typedef in `src/`; `harvest.py` drafts include `types.h`.
   - A field enters a shared header when at least two matched functions read it at the same offset with the same type; the
     recovered layouts (`config/recovered/sly2_structs.h`) are mostly `field_0x...` gaps and Sly 1's offsets do not carry over, so
     the evidence is our own matched code. A local struct's name does not identify a class: the 28 local `XF` bodies describe at
     least five different types (a 2D transform of six floats, an object with an act list at 0x90, one with a kind at 0x98...).
   - Pilot done 2026-11-09: `include/so.h`, first a flat view (now the class below) of `SO`'s first 0x150 bytes with the nine fields two or more functions agree
     on (`psoParent` 0x10, `proot` 0x14, `grfo` 0x28, `pxfLinear`/`pxfAngular`/`pxfRoot` 0x58-0x60, `pphys` 0xE8, `poxa` 0xEC, `grfso`
     0x148), the unknown gaps named by offset, and offset checks the PS2 build enforces (a negative array size on a moved field;
     gcc 2.95 has no `static_assert`). 21 of the 72 files that declared their own `SO` moved over (20 per-function sources, one
     whole file): drop the local struct, include `so.h`, rename 0 to 3 fields. All 21 score 0 again (`try.py`, `make unit`), `make elf`
     PASS, reports unchanged. Cost: one scripted pass and one hand fix (a same-named field of another struct), two compiles per file.
   - Classes and virtuals done 2026-11-09: `include/lo.h` (`BASIC`, `LO`) and `include/so.h` (`SO : LO`) are real C++ classes.
     Retail's class table (0x2BAAE8, `config/recovered/class_diff.tsv`) names them by their vtables: class 2 (0x50 bytes, 48 slots:
     `InitLo`, `SetLoParent`, `UpdateLo`...) is `LO`, class 48 (0x150 bytes, 75 slots: `InitSo`, `UpdateSo`, `ProjectSoTransform`...) is
     `SO`; Sly 2 has no separate `ALO` level. g++ 2.95 puts the vtable pointer after the own fields of the first class with a virtual
     (measured: `struct LO : BASIC { virtual...; char lo[0x40]; }` puts it at 0x4C), so retail's pointer at 0xC makes the root class
     (class 0, 0x10 bytes) 0xC bytes of fields plus the pointer; class 155, the other branch from the root, shares slots 1, 2, 4 and 5
     with `LO`, so slots 1 to 6 are the root's. An entry is 8 bytes (delta, index, function) and slot n sits at 8 * n, so the 75
     virtuals are declared in slot order, named after the function retail puts there (`Slot<n>` while unnamed), with a signature only
     where a matched caller shows it. A real virtual call compiles to retail's sequence (`lw` vptr, `lh` delta, `lw` function, `jalr`,
     `addu` in the delay slot): 15 matched functions now call through `pso->FIsLocked()`, `pso->Remove()`, `attached->SetParent(...)`
     instead of `vt->fn((char *)pso + vt->delta)`, all scoring 0. The PS2 build checks `sizeof` (0x10, 0x50, 0x150) and every offset.
   - Fields added by the same two-reader rule: `cgeom`/`ageom` 0xE0/0xE4 (two files call the element `GEOM`, two `PART`: one array
     of 0xB0-byte elements, named `GEOM`), `uFade`/`duFade` 0x12C/0x130. The 0xEC conflict resolved: the two files that read
     `pphys` at 0xEC read `pcontact` at +0x6C of the object, next to `owner` +0x60, `first` +0x64 and `pmqList` +0x68 of the
     `poxa` readers: one `OXA`, misnamed.
   - Derived classes and children (2026-11-09): every function was mapped to the classes whose vtable holds it, which ties a matched
     function to its class without trusting local names. `include/slotso.h`: `SLOTSO`, class 96 (0x250 bytes, derived from `SO`:
     `UpdateSlotSo` is its slot 16, `AccelSlotSoRotation` 70, `FAbsorbSlotSoWkr` 75); 3 of its files moved, two of them with virtual
     calls on the derived object (slots 29 and 31). The child list: `SO::ploChildFirst` 0x64 and `LO::ploNext` 0x24, walked by three
     matched functions that call their own slot on each child (slots 20, 26, 27, recursive virtuals). A field needs one reader when
     the reader is a method of the class, two when the class is only guessed from a local name, and never contradicts another
     reader (the rule is at the top of `include/lo.h`).
   - `DL` (2026-11-09): `include/dl.h` holds `DL`, `DLE` and `DLI`, named after Sly 1's decomp (CC0) and laid out from Sly 2's own
     code; retail's mangled `InitDl__FP2DLi` and `ClearDle__FP3DLE` show the types existed. The whole `dl` module (`InitDl` to
     `CPvDl`, 10 functions) now compiles from them, and so does the iterator helper five functions had copied word for word
     (`PushDli`, `PvFirst`, `PvStep`, `PopDli` around the iterator list `g_2dd2fc` that `RemoveDlEntry` fixes up), now one inline set
     in the header. `SO::dlChild` (0x64) is a `DL`, which brought `InitSo` over. The children's link at 0x24 is not declared as a
     `DLE`: its `prev` would be 0x28, where retail reads `grfo` with `ld` (noted in `lo.h`). 15 of the 16 files with their own `DL`
     moved (`CloseFrame` defines its own `QW`).
   - `XF` (2026-11-09): `include/xf.h`, 0x100 bytes (`func_00131B60` walks `ALO::axf` in steps of 0x100). Not in the class table.
     Every field comes from functions that certainly hold an `XF` (through `SO::pxf*`, `ACT::pxf`, `SO` slot 51, `SetXfKind`'s
     argument, or an `*Xf*` name). The matrices settled: Sly 1 splits each into `MATRIX3` + `VECTOR`; Sly 2's readers treat
     `mat` (0x00) and `matWorld` (0x40) as one 4x4 `MATRIX4` each, row 3 being the position (`TranslateSoToPos` copies them with
     quadword moves and writes row 3; `GetActvalPositionGoal` and `GetSoCpdefi` read rows 3 as quadwords). The shared `MATRIX4`
     gained a quadword view of its rows (`union { float mat[4][4]; QW row[4]; }`): all 21 of its users stay byte for byte.
     Then the act list 0x90, `dof` 0x94, `kind` 0x98 (signed; `SleepXf` matches with it too), `id` 0x9C, `pxfParent` 0xA0
     (`Mount_SetState` and `func_0017ABC8` had it as an `int` passed to `ConvertXf*`), `generation` 0xA4, `vel` 0xB0, `posGoal`
     0xC0, `velGoal` 0xD0, `accel` 0xF0. 0xA8 is a union by kind: a moving `XF` keeps its arrival time there
     (`GetActvalPositionGoal`, `func_001C8918`), a mirrored one its `XFMIRROR` (`LoadXfMirrors`). 28 functions moved, two of
     them inside whole files; one raw-offset cast went (`TranslateSoToPos`). The 5 local `XF`s left are other types the workers
     also called `XF`: a 2D transform of six floats, and the segment type of `aseg`/`asega` (floats at 0x80, 0x84, pointers at
     0x88, 0x8C, a short at 0x9A).
   - `CRef` (2026-11-09): `include/cref.h`, Splice's script value, the most copied local type (456 files). Sly 1's names (`m_tagk`,
     the `TAG` union); Sly 2's size, 8 bytes (`func_001239D8` reads `aref[1]` at 0x8); Sly 2's own tag values, each read from the
     setter that writes it (`TAGK_S32` 0x15 ... `TAGK_Method` 0x22, `TAGK_Void` 0x24; the order is not Sly 1's). 304 of the copies
     were generated Splice bindings with a 16-byte `CRef` inside a frame struct (`struct L { ...; int pad[2]; CRef ref; int a; }`):
     padding that only sized the frame, which the matching rules do not allow, around explicit calls to the copy constructor and
     the cleanup. Retail shows `CRef`'s special members: no default-constructor call, an out-of-line copy constructor (0x1291A8)
     used to return a `CRef` by value, and an inline destructor calling `Decref` (0x129EC8) with `this` alone (an out-of-line one
     would also pass g++'s in-charge flag, which retail's calls lack). With those members 244 bindings are real C++: they return
     a `CRef` by value, discard `RefSetArgsFromSplice`'s result and let the compiler insert the copies and cleanups, and they
     match (`config/matching/symbol_addrs.txt` gains the members' mangled names for the scorer's call check). 9 more set their
     result with a setter (`CRef ref = RefSetArgsFromSplice(...); ref.SetBasic(...); return ref;`), which schedules as retail only
     when the setters return `CRef &` (retail's setters end with `return this`). 6 hand-written sources read a returned `CRef`
     as a temporary (`RefGetGameSaveValue(key, ...).m_tag.m_n`), the compiler's cleanup replacing their explicit one. With the
     36 sources that only take `CRef` pointers: 295 files. Still local (195 files): bindings outside the templates, 39 bindings
     whose result `CRef` sits between their other locals (retail's frame keeps its address in a saved register; a plain
     initializer cannot place it there), and hand-written sources with other cleanup patterns; each needs its calls rewritten as
     the compiler's.
   - Status: 46 of the 72 files that declared their own `SO` use the shared classes, and 20 hand-written vtable calls are real
     virtual calls (`make elf` PASS, reports unchanged, every converted function links from C). The other 26: `func_001F3CC8` needs
     `GLOBSET` (0x80); derived classes with one matched file each (classes 85, 87, 103, 107); `SLOTSO`'s init function (unnamed float
     constants) and `FAbsorbSlotSoWkr` (an object of unknown class at 0x1C8); fields only one guessed reader shows (0x40, 0xB8,
     0x138...); opaque uses; `Carry_Attach`. 288 files still write vtable calls by hand on other classes. Next: the class table's other
     families (`GUARD`, `JT`, `GOAL`...), the `CRef` remainder, and the `aseg` segment type.
   - `SO` remeasured (2026-11-13): 13 sources in `src/` and 4 drafts in `nonmatching/` still declare a local `struct SO` (the "26" above
     counted every form). Six sources moved to `so.h` (`make elf` PASS, each scoring 0, `make unit` links, reports unchanged): the
     world-load scan (`func_001CD9E0`, `stamp` is `islot`), `AdjustVehicleNewXp`, `Pripg_InitSo` (a `PRIPG : SO` with its field at 0x150), `func_00229F88`
     (0x16C, three `LO *`), `SetPrizeSpewerObject`/`RenderPrizeSpewer` (one `PrizeSpewer : SO`) and `func_0021C0D8` (`FRAGILE : SO`;
     the hand-written vtable call is `Remove()`, slot 9; this file is not one of the 195 whole files, so `try.py` is its proof). Left in `src/` (7):
     `func_001F3CC8` (needs `GLOBSET` 0x80), `CSo_LoadFromBrx` (3 virtuals, slots 51, 63 and 64, no signatures, and `GLOBSET`), `func_001F5FF8`
     (0xB8 count has two readers, the 0xC0 entry pointer one), `func_001F2768` (0xD0 flags, one reader), `UpdateJtStand` (a local `SO` and `JT`; 0x4C is
     inside `LO`'s unknown range, one reader), `AddJsgContext` (a vtable call on slot 0x298/8 = 83, no signature) and `FBounceLeaf`, whose local `SO` is a
     two-pointer struct of another type, not the class. Nothing here needs a new field without a second reader.
   - `LO` remeasured and moved (2026-11-13): 30 sources in `src/` declared a local `struct LO`; 14 now use `lo.h` (11 per-function, 3 whole files;
     `make elf` PASS, each scoring 0, `make unit` links, reports unchanged). Field readers moved to members (`oid`, `grfo`, `grfSw`, `psoParent`) and
     hand-written vtable calls became virtuals: `Add()`, `Remove()` (slots 8, 9, `ShowHideLo`, `LoadExplgFromBrx`), `RemoveAloHierarchy()` (22),
     `HandleSpliceEvent(...)` (3, three one-line wrappers with ids 5, 6 and 0x1A), `PmatWorld()` (31, `GetScriptPose`), `Slot37(void *)` and `Slot32(void *)`.
     Left (16): fields past `LO`'s 0x50 that only one source reads (`ShowReconLinks` 0x100, `GoalHit_Update` 0x35C, `missile_proxy`
     0xE4, `sm_so_1f1900` 0x230, `AppendPloarray` 0x64), a pointer typed `int` in the source (`PloNew`: `psoParent` is 0x10), slot signatures to learn
     (`ReleaseRip` calls slot 5 with an id and a pointer; `fun_001C6CE8` calls 76, beyond `LO`'s slots), a local `ALO` (`CloneAloHierarchy`) and sources
     I did not open (`UpdateMatch`, `PostLoMessage`, `Subscribe`/`UnsubscribeLoObject`, `fun_00204F78`, `unsorted_194F48`, `ReleaseMurrayObject`).
   - `CLONESET` and `TIMEDCALL` (2026-11-13): `include/cloneset.h` (0x6C bytes, the world's clone-set table, both readers agree) and
     `include/timedcall.h` (`TIMEDCALL`, 0x14 bytes, with the Splice `CPair` it keeps). `InitCloneSets`, `InstantiateClone`, `AddSwTimedCall`
     and `CancelSwTimedCall` moved, each scoring 0. That unblocked two whole files, `lo/OnLoAdd_file.cpp` (28 functions) and
     `new_1c90d0/MakeCloneId_file.cpp` (33): `make elf` PASS, `make unit` links both whole. 197 of 209 files are whole now. `CPair` itself has 27
     local copies left (the merged `OnLoAdd_file.cpp` keeps three renamed); `RefOpScheduleCallback` has its own `CRef`, so it keeps its `TIMEDCALL`.
     `NODE` is not a class: 20 sources reuse the name for unrelated list nodes, so no header; it only matters where two sources of one
     file clash, and the merger renames those. `TAGK`, the other name on the 2026-11-11 list, is `cref.h`'s enum; nothing to share.
   - Whole files, 2026-11-13 (each candidate tried with `make_whole_files.py --only <start> --write`; 199 of 209 whole, 1,847 functions):
     `SolveSw_file` and `so_wr_22b720` now prove. `SolveSw`: `sw.h`'s `NODE` (the world's list at 0x3D1C) is `SWNODE` (it never was the
     oxa node of `func_001F8E90`), and the oxa `NODE`, `OXA` and `PHYS` of its three sources are written once. `so_wr_22b720`: the two
     `UNoise` functions are C++ overloads (`UNoise(int)`, `UNoise(float, float, float)`, same symbols) instead of hand-mangled
     `extern "C"` names, and `GFromOnz` calls the C `UBias__Fff`. Still not whole (the merger's own error): `po_screen_210eb0` (128
     functions: `B_003E106C` is a list object in `LoadBlotFromBrx` and a `Node *` in `func_002127C8`/`func_002124F0`, and more of that
     kind behind it), `SyncVBlank_file` (`B_002DFB40` typed `char`, `CRITSECT` and via a cast, `QW` as a struct, hand-mangled
     `EnterCritSect__FP8CRITSECT`), `StartupJmt_file` (`func_001AE928(s32 *)` called with a `char *`), `PloFindSpawn_file`
     (`PloFindSwObject_thunk` declared with two argument types), `QueueSwCallback_file` (0x5C8 against retail's 0x5B8) and
     `PsoHitTestLineObjects_file` (0x390 against 0x394), plus the four with per-function flag lists (`RefOpRandom`, `PeaFindAsegLabel`,
     `SetRhythmState`, `rog_path_1be398`). None of the first four is a class: each is one callee or global written with several types.
   - `SW` (2026-11-10): `include/sw.h`, the world, class 1 of the class table (0x4790 bytes, derived from the root class; Sly 1's
     derives from `LO`, Sly 2's does not). The game keeps one, a static global at 0x3DD490 that 440 matched files reach, and the
     `*Sw*` functions take its address, so a field there needs one reader. 61 fields from 0x150 to 0x4774: the job and task
     pointers (`SetSwCurrentJob`, `SetSwCurrentTask`, `SetSwRestartTask`), the camera focus (`SetSwFocusBase`/`Override`), the
     clone sets, the slot heaps of timed calls, callbacks, message queues, hit effects, ripples and workers, and the save paths,
     named after the strings retail hands `PsavepathNew` for each (`dt`, `loot/ccoin`, `flags/lang`, `flags/nMixerMode`...;
     `ApplyOptionsFromSave` reads them in the same order). `SLOTHEAP` (Sly 1's name) is 0x18 bytes in Sly 2: heaps sit back to
     back at that stride; `PblipgNew` reads its free slot (0xC) and fixed size (0x14). All 55 linked files with their own
     `SW` moved, all scoring 0, `make elf` PASS, reports unchanged. 14 of the 18 unmatched drafts with their own `SW` moved
     too, each at its old score (save paths typed `SAVEPATH *`, `StepStgSwitch`'s object renamed: it is a Splice-callable
     switch, not the world). Left: three that disagree on the 0x30-byte target entries at 0x4680 (offset 0 an int or a
     pointer, 0x14 an int or a float) with no matched reader to decide, and `ExpireSwWkrs`, one word worse with `dl.h`'s
     `PushDli` (its draft stores the fields in another order). The last 20 settled more:
     the world's search scope (0x3F0C) and `LO::pscope` (0x3C) are pointers to one 0x28-byte `SCOPE` (`AllocSwBuffers` allocates
     the world's; `RefOpFindNearestObject` picks either, `InitCloneSets` writes its 0x24), the load request at 0x3BF4 is a
     0x4C-byte `LOADREQ` whose first word two functions read as signed flags, and the table at 0x3F14 holds `GRFENTRY`
     pairs (flags, `LO *`), with `LO` 0x40 holding the flags until the object enters it and its entry after (`AddSwGrfEntry`;
     `AddSoLoHierarchy` tests bit 0 to tell them apart). `LO` slots 8 (`Add`), 25 (`SetCloneId`) and 37 gained their
     signatures, so `InstantiateClone`, `InitCloneSets`, `SolveSw`, `func_001CDA80` and `AddSoLoHierarchy` call them as
     virtuals; `SO` 0x70 is where `AddSoLoHierarchy`'s walk of `dlChild` stops.
   - `ALLOCREQ` (2026-11-10): `include/alloc.h`, the size and alignment the world's and the stack's allocators take by address
     (`PvAllocSwImpl`, `PvAllocStackImpl` and their `Clear`/`Copy` forms), copied as `ALLOCREQ` or `REQ` with three spellings of
     its fields in 114 sources. All moved: 83 matched per-function sources and 5 whole files (`make unit`), each scoring 0, and 26
     unmatched drafts at their old scores. Two other local `REQ`s are different types and stay.
   - The player (2026-11-10): `include/po.h` (`PO`, class 50, 0x180 bytes), `include/step.h` (`STEP`, 51, 0x2C0), `include/jt.h`
     (`JT`, 52, 0x1320) and `include/sly.h` (`SLY`, 53, 0x2060). `JT` has no factory: `InitBentley` calls `InitJt`, and Sly (53),
     Murray (54, 0x1B00) and Bentley (55, 0x1880) derive from it. Four player vtables were found by the slot that holds
     `SetJtFocus`: `JT`'s own at 0x2CBE68 (its slots 88 to 92, 94 and 103 point to one stub, `func_0023C820`), Sly's at 0x2D2E98
     (`InitSly`, `LoadSlyFromBrx`), Murray's at 0x2D44C8 and Bentley's at 0x2CB230. The class table itself records none of
     53's or 54's, which is why `JT`'s methods were first misread as Sly's. A field is read or set by a method of the class
     (`InitJt` sets 20, the vtable slot is listed), by a function that calls one of `JT`'s own slots on the object (88 and up
     exist only in the player family), by one whose other fields agree with those, or by two readers that agree. The local
     `JT`s showed how far apart the guesses had gone: `UpdateJtBounds` declared 17 bounds where three fit before Sly's state at
     0x18C8 (read by five Sly methods), and `UpdateBentleyActive` read `InitJt`'s float at 0x1020 as an int. Slots 88, 93, 95, 99,
     100 and 102 have signatures, and 7 functions call them as virtuals. 29 matched sources use the headers (14 by script, 6
     with virtual calls, 9 from raw offsets such as `*(int *)(pjt + 0x18C8)` to members), all scoring 0. A second pass added
     the held loot (0x11A8, five readers, one of them collecting class-52 objects), the gadget slots (0x1180, read by
     `PostJtLoad`'s callee through slot 103), the carried object (0x9A0, after a class-52 test), and Sly's step-aseg table
     (0x1720, slot 90) and cane target (0x18C0): 9 more sources moved, and `SpendJtGadgetPower` got its name back from an
     old field rename. 24 sources still declare a local `JT`-like struct: single readers (0x18D8, 0x1854, 0x218), Sly's or
     Murray's range from a function not known to hold either, Bentley's own fields, and other types (a world at offset 0).
     `include/murray.h` (`MURRAY`, 54) and `include/bentley.h` (`BENTLEY`, 55) followed, from their vtables (0x2D44C8, 0x2CB230):
     `InitMurray` and `InitBentley` set most of their fields, and the two set the same values in `JT` (0x1000, 0x1098 to 0x10B4),
     which made those `JT` fields. Bentley's six gadget entries are a `BENTLEYSLOT` array at 0x1824. `LO` gained `oid` (0x18),
     `STEP` the goal velocity (0x190), the jump time (0x20C) and the default animation (0x268, slot 90's fallback in Murray and
     Bentley). 32 sources moved, among them both inits, `UpdateMurrayActive` and `UpdateBentleyActive` (slot 99 called as
     `FCanUseGadget`). 9 still declare a local copy: single readers (0x1AD0, 0x16D8), hand-written vtable calls on Bentley or
     on the carried object, layouts the converter cannot read (a union, `SetMurrayLiftState`), and one whose field at 0x150
     contradicts `PO`'s controller.
   - Guards and goals (2026-11-10): `include/stepguard.h` (`STEPGUARD`, class 56, 0x1010 bytes, Sly 1's name; derived from
     `STEP`, no vtable of its own like `JT`) and `include/goal.h` (`GOAL`, class 155, 0x30 bytes, the root's other branch).
     `STEPGUARD`'s methods are the slot functions its eleven subclasses (57 to 67) share and `STEP` does not; it adds slots 88
     and 89. `GOAL`'s own methods prove its actor at 0x10 (a `STEP`: `Goal_FillVjoy` reads its heading) and its child at 0x18.
     14 sources moved to `STEPGUARD` (`PostGuardLoad`, `OnGuardAdd` and `UpdateGuard` among them, with virtual calls) and 43 to
     `GOAL`: a local goal layout becomes a local subclass, `struct GOAL_<address> : GOAL`, keeping its fields from 0x30 until
     the subclasses (GoalBrain, GoalAnim, GoalHit and about fifty more) get headers. 10 unmatched drafts moved at their scores.
     48 local guard layouts remain: most belong to functions no method or second reader confirms yet.
   - Status (2026-11-11): open. Next types, in order of what they unblock: `TIMEDCALL`, `CLONESET`, `NODE` and `TAGK` (each
     defined differently by two sources of one retail file, so 4 files cannot build whole, item 2); the goal subclasses; the
     classes the data regions of item 3 need. Left over: 24 local `JT`-like structs, 9 Murray/Bentley copies, 48 guard layouts.
   - Editing `include/` changes the scorer fingerprint: do it between waves, after `claim.py land`.
   - The tie-break rule ([contributing/code-cleanup.md](contributing/code-cleanup.md)) applies now: of two wordings that both
     score 0, the typed one lands. `make cleanup` warns on padding members, raw offset casts and hand-written vtable calls in added code.
2. File boundaries found in retail, as sly1 does: the constructor list gives each file's end, shared static data and
   `.rodata` grouping give its start, and a file is proved by building it whole, with its unmatched functions
   included from assembly (`INCLUDE_ASM`). Replaces fixed windows of `src/` with real files. Wanted (Theo, 2026-11-06).
   Status (2026-11-11): 195 of 209 files whole, 1723 matched functions built in them; the 14 left are a tail picked up along
   the way (details at the end of this item), and the 826 low-confidence boundaries are checked as item 3's first stage,
   since a wrong boundary puts data in the wrong file. Item 3 is next.
   Stage 1 (2026-11-08): the constructor list at 0x2C85C0 gives 209 verified file ends (210 `_GLOBAL_$I$` wrappers, each after its
   `__static_initialization_and_destruction_0`; the linker builds the list, SN's compiler writes no `.ctors`); `modules.tsv` groupings straddle
   them (139 of 209 spans hold several modules). Stage 2: `src/memory-bez/ary.cpp` (0x116CA0-0x117030, 11 functions, two from `INCLUDE_ASM`)
   builds whole and the image stays byte for byte (`config/us/whole_files.tsv`, `make unit UNIT=src/memory-bez/ary.cpp`). 181 of the 209 files
   (about 405 KB) can use the same path as it is; 26 need the file's own `.rodata` placed (item 3); 2 mix per-function flag lists. Stage 4: 78
   whole files (276 matched functions) build whole; five more on 2026-11-09 (83 files, 304 matched functions). Stage 5 (2026-11-08): the whole file is the only record of its functions. `make src` publishes
   no per-function copy of them (276 files, 223 KB, left `src/`; `src/MANIFEST.tsv` gives them `whole_file` and `symbol`); objdiff cuts each one
   out of the whole object and PAL reads it there at its offset (both reports unchanged); a new match inside a whole file lands by replacing its
   `INCLUDE_ASM` line and re-proving the range (`make_whole_files.py --land`, run by `record.py`). Matching stays per function in scratch
   (`data/matching/src/fn`, `try.py`). Stage 6 (2026-11-09): `link_image.py` links a whole file's own `.rodata` at retail's address and `make_whole_files.py` proves it (four more files convert and the image stays identical), but `make_objdiff.py` `cut_function` cannot cut a function that reads `.rodata`, so those files were held back (`exclusion`) until objdiff could (stage 8); landing them gains no data bytes anyway (their literals already count through the per-function objects). Still open: one flag set per file, counting per file instead of per module, and the 826 low-confidence
   cuts inside a span.
   Stage 7 (2026-11-10): 26 more files build whole (109 files, 463 matched functions). Re-proving the 98 left showed 30 that
   already matched byte for byte but were refused for m2c leftovers: 44 of their 45 per-function sources were rewritten with
   struct members (local structs, `field_0xOFF`) at score 0, and 26 files then proved. The other 72 still fail: 67 mix C and
   C++ sources, and 328 of their 348 C sources already compile and match as C++ inside `extern "C"` unchanged; what stops them
   is clashes between sources in one unit (prototypes and types the first source declares differently) and 20 C sources with
   C-only idioms (`void *` arithmetic, pointer-integer comparison).
   The merger then opened `extern "C" { }` blocks into their items, so a differing declaration inside one is compared and
   renamed like any other: 11 more files proved, and 37 more matched byte for byte but for m2c leftovers. 89 of their 90
   sources were rewritten with struct members at score 0 and 23 of those files proved: 143 whole files, 925 matched
   functions. Three more merger fixes (a `static` item in an `extern "C"` block keeps no prefix; a local struct named like a
   shared header's type takes the address suffix; in the rename mode a declaration's linkage is compared, and a C declaration
   of a mangled name takes a name of its own) and 122 more rewritten sources (m2c leftovers, C-only idioms) brought it to 172
   whole files, 1343 matched functions. Stage 8 (2026-11-11): `cut_function` carries the whole object's `.rodata` into the
   cut of a function that reads it (a jump table entry into the function is rebased), so `make_objdiff.py` cuts those
   functions too and `exclusion` no longer holds back a file for its own `.rodata`: 178 whole files, 1374 matched
   functions, reports unchanged. 206 more rewritten sources (m2c leftovers, C that did not compile as C++ in one unit) then
   brought it to 195 whole files, 1723 matched functions. Left: 5 files whose sources declare one callee or global with
   different types (gs, jump, po-screen, `PloFindSpawn`, so-wr: `InitMeter`, `CploFindSwObjectsByClass`, `UNoise`, ...),
   (2026-11-13: see "Whole files, 2026-11-13" below for the 10 left) 2 that
   compile with a different size (0x149A50, 0x14CC4C), 1 waiting on 0x153128 (score 0 typed only through a steering
   local), 2 with per-function flags.
3. Data from C (code passed 80% on 2026-11-08, so this is open), by sly1-decomp's rule, ruled 2026-11-08 ([contributing/exceptions.md](contributing/exceptions.md) "Game data
   defined in source"): a global is defined in C only where its initial value reproduces retail's bytes at its address, one file defines it, every other
   file declares it `extern`; the defined bytes count as matched data. On 2026-11-09 20.36% of data (205,995 of 1,011,732 bytes; 33.92% on 2026-11-13: 489 typed `.data` groups from
   `make_data_files.py`, plus a function's own literals and jump tables, `data/rodata-c`). What can ever be C: `data/rodata` 296 KB and `data/data` 199 KB (49% of data); `data/irx` 474 KB (IOP modules) and
   `data/vutext` 34 KB (VU microcode) are not game C. A pilot on `HitFx_GIntensity` (2026-11-08) found the build side missing, not the ruling: the
   two constants it reads (`g_2bdce0`, `g_2bdcf0[3]`) are in `.data`, not `.rodata`; a `const` scalar is folded into `lui`/`mtc1` (score 24) and a
   plain definition lays out 8 bytes short of retail's gap; `link_image.py` places only an object's own `.rodata`, and `derive_rodata_base` assumes
   section-symbol relocations. Per-global sweeps are small (18 `.rodata` externs, 178 bytes behind matched functions; 674 `.data` externs, 103 KB, 129 of
   them over 1 KB). First global defined in C (2026-11-09): `src/crv-lo/data_2bdce0.cpp` defines `g_2bdce0` and `g_2bdcf0` as `float[4]` (retail's two 16-byte vectors; the earlier "8 bytes short" was the wrong type), listed in `config/us/data_files.tsv`; `link_image.py` links its `.data` at retail's address (`.dd_<address>`) and checks the bytes, `make_objdiff.py` counts it (data 8,375 -> 8,407 bytes). Remaining: `.bss`, more regions, the list feeding the report per global. The real work is whole data regions per file (labels to the next label, typed from what retail's code does), `.data` and `.bss`
   sections placed at retail's address (`-fdata-sections`), and a list of the defined globals feeding the report, as sly1-decomp does. Depends on 2.
   Data regions are typed with the shared headers of item 1, not with new per-file structs.
   `.rodata` from C (2026-11-11): `make_data_files.py --section rodata` writes the `.rodata` pieces as `extern const` globals
   (this compiler places them in `.rodata`; every symbol is made local, the names resolve through the link script as for
   `.data`) and leaves out what a compiled object may own (`build/image/owned_rodata.tsv`, written by `link_image.py`: a
   function's or a whole file's literals and jump tables), the jump tables of unmatched functions (code labels) and plain word
   arrays over 64 elements, which need a type from the code that reads them. Ruled 2026-11-11 (Theo): a plain word array over
   64 elements is typed data only with `// data-ok: typed from <reader>` (`check_source.py`, run over every data file by
   `make repo-check`); the generator now leaves such a label out, and a byte array over 64 elements other than a string, and
   cuts its group around it. The 96 KB table at 0x262380 is typed by hand from its reader `PeopidFind`: `include/splopt.h`,
   12,010 `SPLOPT`s in 199 class runs indexed by `ARYSPLOPT RO_00279AD0[199]` (a file carrying `make_data_files.HAND_TYPED`
   is kept when the tool rewrites). 23 more tables typed by hand from their readers (2026-11-11): the property lists of
   `SetSoProperties` (`include/soproperty.h`; Sly's, Bentley's, Murray's and three more), the loading logo's mesh
   (`include/loadinglogo.h`), the gadget menu pages (`include/gadgetmenu.h`), the rumble patterns, the shop's loot rows, the
   epsel label rows, the sm-so drop tables, `UpdateCd`'s CRC-32 table, `PostScriptMessage`'s argument index, CD RPC buffers
   and an SDK float table; tails no code reads stay assembly. Data 20.36% -> 33.86% (342,533 bytes). Left: 5 word arrays no
   reader types (3 SDK blocks copied wholesale to kernel addresses, the 128 KB bitmap `D_0027A790` whose pixels nothing
   reads, `D_002BCD04`, whose label sits 4 bytes inside its 32-byte records), 151 jump tables of unmatched functions (11 KB),
   6 SDK byte tables (2 KB), 20 groups where Splat's labels split a word, and the 9 KB compiled objects own.
4. **Port-facing metadata, no code change.** A layer column in `src/MANIFEST.tsv` and the registry (game logic, engine, platform:
   GS, VIF and DMA, IOP, memory card, pad, VU microcode); JSON exports of symbols, the class tree, vtable layouts and struct offsets
   generated from the headers; hardware access behind named macros or inlines only where retail's bytes are identical. Depends on 1.
5. **Matching on a measured lever only** (procedure: [AGENT_WORKFLOW.md](AGENT_WORKFLOW.md)). Waves yield about 20 bytes per claimed
   function and a far near miss costs about 70k tokens at 1 in 8; no wave starts without a lever measured on a pilot.
   - Done 2026-11-09: the 162 remnants (chunks nothing reaches that never transfer control) are a blocker kind of their own
     (`make blockers`); the open count went from 633 to 471.
   - Then the levers, each measured before a wave: classify the 261 far near misses by diff cause (`classify_diffs.py`); draft
     the SDK giants biggest first (drafting is what is left there, not toolchain). Measured and closed: no generator-style family
     is left among the open functions (no group over 12 by module, name or size); reorder-mode assembly for the SDK range
     (negative, 2026-11-09).
   - A worker that meets a permanent blocker reports
     one line of what it computes (`SKIP wall <semantics>`); the lead records it in `config/matching/function_status.tsv`, with a note on
     PS2 FPU behaviour (no denormals, infinities or NaNs) where the result depends on it.
6. Done 2026-11-11 (maintainer ruling, PR #45 and the waves after it): framed blockers with at most 5% VU0, MMI and system
   instructions are inline functions (`config/us/inline_functions.tsv`, 75 found), counted as to-do and matched with the shared helpers of
   `include/ps2inline.h` and `include/vu0inline.h`; code fell from 80.25% to 74.42% when they stopped counting as finished, and 24 of
   them matched since (75.22%). Left: 51, among them the largest VU0 functions and near misses at 2 to 25 that stop on GCC internals.
   Since 2026-11-12 the cutoff is 10% (pilot in docs/build/inline-asm-helpers.md: 10 of 10 framed functions at 5 to 10% reached
   score 0 in a scratch pilot; at 10 to 20%, 2 of 10).
   The text below is the plan as it was written.
   Reclassify the permanent blockers that are compiled C, as sly1-decomp did on 2026-11-07: shared inline-assembly helpers for
   VU0, MMI and `max.s`/`min.s`, an **inline** kind counted as to-do, not finished. We will need to do this to keep the report
   honest and match about 106 to 258 of the 853 blockers that are not remnants. First a compile pilot on about 10 functions, then the rule change in
   AGENTS.md; the headline falls by about 1.7 to 4.2 points. See [build/inline-asm-helpers.md](build/inline-asm-helpers.md).

### When a port starts

- Reference C for functions that stay assembly, labelled "behaviour, not original", outside `src/` (a `reference/` folder or the
  port's repository) and never in the reports. An equivalence harness, if built, is optional tooling here or lives in the port.
- A host syntax check (`clang -fsyntax-only` for a 64-bit target over `src/` with a shim header) that writes a warnings report and
  never gates.

### Not goals

The renderer, the audio engine, a platform layer and the port itself live in other projects. "Behaviourally equivalent" C is not
a match and does not go in `src/` or the reports.

## From PATH_TO_100.md (as of 2026-11-21)

Drafted 2026-11-15 from `progress/us/report.json` and `scripts/list_functions.py`. Numbers move; re-measure before each stage.
Order and policy follow [AGENT_WORKFLOW.md](AGENT_WORKFLOW.md) and [ROADMAP.md](ROADMAP.md); the rules are in AGENTS.md.

### Where we are (2026-11-15)

- Code matched: 70.26% (5,533 of 6,061 functions; the 809 permanent blockers are left out of the totals).
- Work queue: 477 unmatched functions: 428 with a draft in `nonmatching/`, 49 without one (SDK range, asm only).
- Data: 33.95% (ceiling about 49%).
- PAL: 99 functions do not reproduce from the same C.

### What "100%" means

Three separate targets. Only the first is a matching goal.

| Target | Meaning | State |
| :--- | :--- | :--- |
| A. C-expressible code | every function outside the blockers scores 0 and `make elf` passes | 70.26% |
| B. Whole image | `make elf` reproduces retail byte for byte | holds today (blockers stay original assembly) |
| C. Data | data defined from C where a reader shows its type | 33.95%, ceiling about 49% |

The 809 blockers (VU0, MMI, COP0, hand-written, remnants) stay original assembly by rule, so exact C tops out near 83% of
all code. Track B is a gate, not work.

### Track A: C-expressible code

Stages run in order. Status: Not Started | In Progress | Complete.

#### Stage 1: the 49 functions with no draft (In Progress)

Why first: no draft means nothing to improve, so each is either a quick win or a measured wall, and the answer feeds every later stage.

- List: `python3 scripts/list_functions.py --status asm --sort size`.
- By size: Haiku up to 400 bytes, Sonnet 401 to 1,000, Opus above. Contiguous functions go to one worker. About ten compiles per function, then hand the best attempt up a tier.
- Most are SDK range (`config/us/sony_gcc29.txt`, Sony gcc 2.9). Use `compile_unit.py` with the sony29 runner; libm needs 991111-01.
- Output per function: a match, or a draft in `nonmatching/` with `MANIFEST.tsv` score, or `SKIP wall <semantics>`.
- Status 2026-11-15: since the list was drawn, these are matched or published (matched: `func_0023E618`,
  `__eh_rtime_match`, `func_002405F0`, `func_0023AA98`, `func_0023AAB8`; drafts: `GetXfDofValue`, `InsertTargetCandidate`,
  `EvaluateAcsb`, `DtSolveJumpLaunch`, `GetJoyXYDeflection`); six more have a blocker note (`0x100000`, `exit_thunk`,
  `0x119BC0`, `0x14C1E0`, `0x243ED8`, `0x241970`). Left: the VU0 and asm-draft group, `__throw`, and the four large ones.
- Exit: every one of the 49 has a match or a draft. Re-run `classify_diffs.py` on the new drafts and record the wall classes.

#### Stage 2: near misses (In Progress)

- Status 2026-11-15: wave S2 (102 drafts scoring 1 to 16) ran with 12 Opus workers; 33 reached 0 (matched code 70.76% to 71.92%, 5548 to 5583 functions). Recurring walls: early `%hi` kept across a call (8 drafts), volatile store in a delay slot (5), pextlw reload (3), VU0 register order (4).

- 102 drafts within 16 words of retail go to Opus, one function per worker, with the earlier attempt and its diff.
- Six integer near misses had no known lever: 0x1733C8, 0x120548, 0x218748, 0x1A5D98, 0x13FAD0 and 0x1C9058; five are matched by 2026-11-16 (see stage 3), 0x1C9058 is a noted wall.
- SDK near misses: `powf` and the 5 libm drafts.

#### Stage 3: levers before waves (In Progress)

- Status 2026-11-16: four more levers landed as matches (matching.md, "What usually fixes a near miss"): scaled index first in an address sum, one `switch` arm per case, `return fixed >> 32` for a truncated `long`, and a table copied from its data global. They took `AddSpawnerOffset`, `bevy_splice_bif_ref_op_eqv` and `PauseSpriteInstance` (waves S6-<addr>) to 0; `StartLoadingLogo` stays at 9 (a high-part register tie, noted). Matched code 73.46%, 5,598 of 6,063 functions. Of the six integer near misses, five are matched; `StartLoadingLogo` is the one left.
- Status 2026-11-15: `VectorFromFloats3` (one helper for the mfc1/pextlw/pcpyld block) landed, 3 matches (`SetVectorCylind`, `SetVectorSphere`, `GetXfDofValue`). Closed with no rule-clean lever: the early `%hi` across a save call (cse-and-pre.md section 4), the VU0 register order of `ScaleByReciprocalX` and `DotProduct`. Volatile store in a branch or jal delay slot (5 drafts): toolchain limit, no assembler fills it. Next: the 4-lane pextlw variant, register-allocation classes, a new wave only where a lever landed.

Waves yield about 20 bytes per claimed function. What moved the number: loop5, `-fmove-all-movables`, `function_flags.tsv`, shared helpers.

- Group the drafts by wall class (`classify_diffs.py`, never an ad-hoc parser).
- One measured lever per class, against a control. Land it, then `rejudge.py` the affected drafts.
- Run a wave only on a class where a lever just landed.

#### Stage 4: inline kind (In Progress)

- Status 2026-11-15: only 12 of the 219 inline-kind functions were still in assembly (all VU0, 24,200 bytes), not 133. Waves S4 and S4a to S4h: 0 matches, 9 near misses and drafts rewritten onto shared helpers (`RefOpMult` 282 to 33, `func_001CC2E8` 105 to 4, `UpdateGuardSensor` 43 to 26 with a `-fno-strength-reduce` row, `UpdateVehicle` 531 to 43, `RenderGlobsetTree` 846 to 547). `ScaleAddTwoX` landed (two users). `RenderGlobsetTree` has a named exception for its microprogram's fixed registers (AGENTS.md, 2026-11-15). Worker lesson: `claim.py take` is arrival order, so one wave per target function.
- Status 2026-11-16 (waves S7-<addr>, one function each): `RenderGlobsetTree` 881 to 328 (the registry's 547 was an older rewrite), with the VIF/DMA stream written as inline member functions of `VIFS`, `matBone` assigned not initialised, the quad copy as four loads then four stores, and the kind adjust as a `switch`; it cannot land while its `vcallms` and `cfc2.i` statements are inline asm (`check_source.py`; the register-variable lines carry the marker). Recommendation, not a ruling: leave the asm ruling until the score is close, since 328 words are far from 0. `func_001B8D30`: the registry's 4 was a draft with its own inline asm and a pointer local; the rule-clean best is 9 (stack slots of the scale temporary, 7 words, plus a late `lwc1`). `func_001CC2E8` 4: matches only with a two-input-operand `DotProductXy` (`vmul.xy` + `vaddy.x`), two instructions and one measured user, so not added to `vu0inline.h` (noted in `walls.tsv`).
- Left: the three above, `UpdateVehicle` (43), `UpdateGuardSensor` (26), `RefOpMult` (33).
- 133 functions, about 11% of code, compiled C that needs the shared helpers (count from before the inline cutoff moved to 10%).
- A new helper goes into `include/ps2inline.h` or `include/vu0inline.h`, measured on more than one function: one instruction each, no register pins, no `"memory"` clobber.

#### Stage 5: SDK range drafting (Complete, apart from four measured walls)

- Status 2026-11-15: `MultiplyUnsignedWide` (libgcc's `umul_ppmm`, one `multu`) landed in `ps2inline.h`; it gives retail's `multu`, `mfhi`, `mflo` in all four 64-bit division functions. `__divdi3` and `__udivdi3` match (the second only with `sony29-01`, now in `config/us/sony_gcc29_01.txt`): matched code 71.95% to 72.23%, 5586 to 5588 functions. `__moddi3` (7) and `__umoddi3` (4) keep an unused 0x20 of frame that nothing accesses; `__umoddi3`'s tail is a split epilogue (`func_0023D32C`).
- Eight SDK near misses ran as single waves: `func_002542B8` 1 (one rodata link word), `func_002358A0` 2, `sceMpegInit` 2, `func_00235780` 2 (with `sony29`), `func_002540B0` 6. Four of them end on an unfilled delay slot where retail filled it; the volatile-store-in-delay-slot wall of stage 2 is the likely common cause.
- Status 2026-11-16: seven more landed as single waves (`S5-<addr>`): `__ieee754_log`, `func_0024D5E8` (7,592 bytes, libmpeg PES header reader), `func_0024FC58`, `func_002358A0`, `func_002542B8`, `__moddi3`, `__umoddi3`. Matched code 72.23% to 73.31%, 5588 to 5594 functions. `__moddi3` and `__umoddi3` need `sony29-01` (the unused 0x20 frame goes away); `__umoddi3`'s split epilogue is a `merges.tsv` row; `func_0024D5E8` joins `sony_gcc29.txt`. `func_002358A0` was not the delay-slot wall: `return fixed >> 32` after merged `<< 32` tails lets gcc fill the `jr` slot (a single-instruction step); `(int)` of a long compiles to a two-instruction truncate and leaves the slot empty. `func_002542B8`'s one word was a second anonymous rodata table: copy the table from the existing `D_002AC838` global instead of a local initialiser. Also fixed: a statement swap from `make search` had broken `__udivdi3` (8); restored.
- Walls (measured, `config/matching/function_status.tsv`): `func_002540B0` (6), `sceMpegInit` (2), `func_00235780` (2), `func_0024C670` (12, plus a v0/v1 swap). Retail puts a constant-address store in a delay slot; Sony's gcc reorg never puts a volatile store there, a plain one folds to the `$at` form, and neither assembler swaps it in. Same class: `0x24C4B0`, `0x2539D0`.
- Resolved 2026-11-16: `make unit` had reported `__udivdi3` from assembly although `try.py` scored 0: `link_image.py` held it back from a stale `build/image/seed.json` (run it with `--fresh` after a repair). The same unit check also surfaced five more functions that never became link candidates (`build/image/skipped.tsv`); all 5,601 matched functions now link from C.
- Left: nothing in the SDK range except the walls above and the libm drafts of stage 2.

#### Stage 6: tail (In Progress)

- Status 2026-11-16: `__throw` (0x23EE78) noted as the same unwind-and-jump wall as `__rethrow`. `func_0021BD18`: the draft's 32 uses raw asm; the helper rewrite (`DotProduct`, `ScaleAddX`, `VectorFromFloat`) scores 71 to 101 (extra saved registers, frame 0x8C0 against 0x8A0), noted. `FireExplsExplso` (0x15C690, 14 VU0 words of 273) still has no draft.

- What is left after stages 1 to 5 is a permanent wall.
- Each gets one line of semantics in `config/matching/function_status.tsv` (PS2 FPU behaviour where it matters).
- Report these as walls. Do not count equivalent C.

Expected ceiling: the 90s of the C-expressible code, not 100%. Stage 6 decides the number.

### Track C: data

- Typed data from C only where the initial value reproduces retail's bytes at its address; `// data-ok: typed from <reader>`.
- Needs types from readers, not matching.
- Finish the 10 whole files still not proved (`po_screen_210eb0`, `SyncVBlank_file`, `StartupJmt_file`, `PloFindSpawn_file`, `QueueSwCallback_file`, `PsoHitTestLineObjects_file`, and the four with flag lists).
- The irx and vutext regions are not game C and stay out.

### Cross-cutting

- `make pal` after each land; commit `config/eu/` and `progress/eu/report.json`. A function that no longer reproduces PAL is a finding.
- Shared types before more matches land on padded structs: `GUARD`, `JT`, the `CRef` remainder, the `aseg` segment type.
- Per stage, before committing: `make check`, `make elf`, `make objdiff`, `make readme`. Run `make` with `PROGRESS=0`.
- Costs: `python3 scripts/cost_report.py` after each large step; append a dated row to `docs/costs.md`.

### Unresolved questions

- Which "100%" is the headline: the report's matched-code %, every function with a draft scoring 0, or image bytes (already true)?
- Reservation: stages 1 and 2 are about 150 functions; stage 4 adds 133. Under the 500 cap, but check the coordination comment first.
- Is track C in scope for this path, or code only?
- Move this into ROADMAP "Next" once agreed?
