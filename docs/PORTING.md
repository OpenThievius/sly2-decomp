# Porting

What a native PC port of Sly 2 needs from this repository, what the Sly 1 port teaches, and who does what. The port itself lives
in another repository; this one stays a byte-matching decompilation ([PRESERVATION_AND_PORT.md](PRESERVATION_AND_PORT.md) "The
rule").

Written 2026-11-21 from a reading of OpenThievius's `wip/native-sly-port` branch (commit `612bc16`, AGPL-3.0-or-later) and a grep of
our `src/` and `include/`. Facts only: no code from that branch is copied here. Our figures were rechecked on 2026-12-29; the port's
findings and the other project's figures are as of their date.

## Where it stands (2026-12-29)

- Every counted US function is matched C (since 2026-12-25). 373 permanent blockers stay assembly (`config/us/blockers.tsv`: 174
  remnants, 163 system, 31 hand-written, 5 VU).
- On a host (clang, 64-bit, no `__mips__`) 396 of 396 headers compile (8 `*view.h` C views are expected not to; `make host-headers`,
  part of `make check`) and 4,363 of 4,425 sources pass the syntax check (`make host-syntax`, report only, first error only:
  `config/us/host_syntax.tsv`). 21 of the 62 failures are pointer casts to a smaller integer.
- This repository never links the game on a host. The port did (OpenThievius, issue 91, 2026-11-30 to 2026-12-05); no host link has
  been attempted since the renames that followed.

## The rule, restated

- Everything that helps a port here is additive: headers, typedefs, asserts, metadata, notes. It never changes matched bytes or what
  counts as matched.
- No "equivalent C" in `src/` or the reports. Host replacements for blockers, inline helpers and platform calls live in the port.
- The port reads this repository read-only and keeps its generated copies in its own build tree.

## How the Sly 1 port works

[OpenThievius](https://github.com/OpenThievius/OpenThievius) builds sly1-decomp (100% of code matched) into a native program,
following OpenRAC's architecture. No emulator, no model of the EE, VU, VIF, DMA or GS as the gameplay path.

| Part | What it does |
| :--- | :--- |
| Build | Compiles sly1-decomp's matched C and C++ directly for 32-bit Linux (i386), through a small ABI header that replaces the decomp's `common.h` (fixed-width typedefs, `mode(TI)` as a 16-byte vector). The decomp checkout is never edited; a staging step copies and patches it. |
| Memory | Maps retail's ELF data at its PS2 addresses, so pointers stay 32-bit and every struct offset stays retail's. Function addresses stored in that data are rewritten to the native functions. Objects are linked by retail address from `config/us/functions.tsv` and `c_data.tsv`. |
| Platform calls | About 30 kernel, IOP, CD, DMA, semaphore and thread entry points replaced by host services, listed by hand in `libraries.tsv`. |
| Backfills | 334 port-only functions (`port/game/sly1-us/hand/`) for what the matched C cannot run as is. Never counted as matching. |
| Rendering | OpenRAC's `DirectRenderer` draws the GIF packets the game emits: 2D works (menus, the memory-card screen). 3D, which goes through VU1 microcode, is unsolved. |
| Status | Not playable. Boots to the memory-card prompt; the intro movie plays only through an opt-in FFmpeg diagnostic; the world renders black. |

### What the Sly 1 port patches

`port/tools/compile_decomp_host32.py` (5,824 lines, 62 rewrites) patches sly1-decomp's text before compiling it, each rewrite keyed
to a file and failing when the text drifts. None of it carries over to Sly 2. Its classes, and where we stand (counts are rough greps
of `src/` and `include/`, comments stripped):

| Class | What breaks on a host | Sly 1 port's fix | Ours (2026-12-29) |
| :--- | :--- | :--- | :--- |
| Wrong prototypes | A callee declared with fewer or other arguments than retail passes: MIPS leaves them in registers, i386 does not | rewrite declarations and calls (`forward_*_arguments`) | some left. `ConvertAloMat` (`SetMurrayLiftState.cpp`) still writes the returned matrix as a first argument; `LoadRotateMatrixRad` is declared `(float, QW)` in places, defined `(QW, float)`; 28 names declared `()` in C |
| Aggregates by value | 128-bit matrices or vectors passed by value: caller and callee disagree on i386 | pass by reference (`normalize_*_abi`) | several matrix functions return by value; not measured |
| Missing returns | A non-void function falls off its end; the EE caller reads leftover `$v0` | supply the return | not measured (`-Wreturn-type`) |
| Uncached aliases | `ptr \| 0x20000000` is a valid EE address, a wild one on a host | strip the alias | 47 lines in 29 files (`0x20000000`, `0x30000000`), 8 with `0x70000000`; `include/ee.h` names some |
| GCC 2.95 extensions | `>?`, `<?`, named return values | lower to plain C++ | still present; `>?`/`<?` have a host branch in some files only |
| Varargs | the formatter steps 8-byte EE argument slots | change the stride | 11 files use `va_arg` or `__builtin_next_arg` |
| Alignment | `f32 x[4]` globals rely on retail's address for 16-byte alignment | add `aligned(16)` | not measured |
| Inline asm | `sync`, `mfc0`, VU0 in function bodies | replace each string | helper headers have host forms, except `microprograms.h`; 4 sources call VU0 microprograms with their own `asm` |
| 64-bit `long` | `long` is 64 bits on the EE, 32 on i386 and Windows | ABI header | 39 lines of bare `long` in 11 files |

## What is different for Sly 2

- **Real C++ classes.** Sly 2's objects use gcc 2.95's layout: the vtable pointer at +0xC after the root's fields, 8-byte slots
  holding a delta and a function. Our headers declare them as real `virtual`s (38 headers). A host compiler puts the pointer at offset
  0 with its own slots, so every field offset of these classes moves and retail's vtables in data stop matching the code, even on a
  32-bit host. Under route A this only matters where code or data relies on retail's offsets.
- **Vectors by value** in 128-bit registers (`VECTOR` arguments and returns), the aggregates-by-value row above.
- **Assembly left.** The blockers need host versions in the port (remnants are not functions). The Sly 1 port needed 334 backfills even
  at 100% matched. No table yet gives each blocker's semantics.
- **Rendering** goes through VU1 microcode in `.vutext` ([game/vu1-microcode.md](game/vu1-microcode.md)), like Sly 1's: the part the
  Sly 1 port has not solved.

## Platforms

The OpenThievius port targets Windows, macOS and Linux. Its only build that runs today is Linux i386: a freestanding launcher that
maps retail's data at fixed low addresses (`MAP_FIXED_NOREPLACE`) with its own `_start` and thread code. That model needs a 32-bit
process at those addresses:

- **Linux:** works today (i386).
- **Windows:** a 32-bit process under WoW64 could, with a Windows loader and threads written for it.
- **macOS:** cannot. macOS has not run 32-bit processes since 10.15, and Apple Silicon has no 32-bit mode.

So "multi-platform" needs a 64-bit build. There are two routes:

| Route | How | Who does it |
| :--- | :--- | :--- |
| A. Native 64-bit pointers | the decompiled source compiled as an ordinary 64-bit program; host layouts, host vtables | the source is typed until nothing depends on retail's offsets |
| B. 32-bit game pointers in a 64-bit program | game memory is one 4 GB reservation whose offsets are the PS2's addresses; a tool rewrites every dereference | OpenRAC (`port/tools/hostgen`, after OpenGOAL): Ratchet & Clank and Going Commando ship this way on Windows, macOS, Linux and Android |

Route B keeps retail's layouts and every console habit (raw offsets, pointers in `int`s, uncached aliases), but hostgen reads C
only. Sly 1's decompilation and ours are mostly C++ (classes, virtuals, constructors and destructors), which is why the Sly 1 port
compiles the source directly instead. Route B for either Sly would first need hostgen to read C++.

## How far from route A

Measured on 2026-11-21 with a scratch script (not in the repository; `clang -fsyntax-only` for i386 and x86-64). sly1-decomp
`8f7a85a`: 574 units, 100% of code and 99.97% of data in C, about 1,300 compiler-flagged sites (842 pointer to smaller integer in 77
files, 421 integer to pointer in 72, 46 64-bit to 32 in 26), 269 raw-offset reads in 76 files, 223 of 293 layout checks failing on
x86-64 and 32 (4 headers) on a modern i386 compiler. It has `sptr`/`uptr` and `tools/modern_check.py`.

Our figures of that day are obsolete. Today:

- Code and data are 100% C outside the blockers and `config/us/original_data.tsv` ([README](../README.md)).
- `python3 scripts/check_cleanup.py --all` counts in `src/`: 35 cast offsets, 15 `char *` offsets, 18 hand-written vtable calls, 17
  padding members, 1 local copy of a shared type.
- `include/types.h` has `sptr`/`uptr` for addresses kept in integers.
- Layout checks compile only for the PS2 (`#ifdef __mips__`), so a host build reports nothing. On 2026-11-21 a modern i386 compiler
  moved 63 checked fields (the vtable pointer goes to offset 0): retail's layout survives only with gcc 2.95's ABI. A failing check is
  not the cost under route A; code or data that assumes retail's offsets is. `int` fields and padding that hold pointers without a
  cast are not counted by any compiler.

## Recommended route: A, for both games

- **Sly 1, now.** The OpenThievius pipeline already compiles the decompiled source directly; going from i386 to x86-64 continues it:
  fix the flagged sites (mostly by typing them `sptr`/`uptr` or as real pointers), drop the mapping of retail's data, and the
  32-bit-only parts (the fixed mapping, the freestanding Linux launcher) go. Route B would mean dropping that pipeline for a tool
  that cannot read its C++.
- **Sly 2.** Shared types, data from C and host-portable source all keep the bytes and are mostly in. With classes compiled natively
  and nothing reading them at retail's offsets, the `virtual` layout question goes away.
- **What route A cannot avoid:** host versions of every blocker, and assets converted at extraction where the game loads disc data
  containing 32-bit pointers (not yet checked: whether Sly 2's level loaders read field by field or relocate raw blocks).

## Left on our side

Each keeps `make elf` byte for byte.

- **Exports** in sly1-decomp's schema (`config/us/functions.tsv`, `c_data.tsv`, symbols, class tree, vtable layouts, struct offsets):
  not made.
- **One line of semantics** per blocker.
- **Prototypes:** make the remaining declarations match their definitions (3,163 differed in type on 2026-12-27, before a further
  pass).
- **Host forms** for `include/microprograms.h` and its callers.

## What this repository gives a port

All additive. Host rule: a pad is a fixed size, never computed from `sizeof` of a type that holds pointers.

- **Host forms** of `ps2inline.h`, `vu0inline.h` and `vu0class.h` (off `__mips__`), with one `Sqrt`. Float results can differ in the
  lowest bit (the PS2 has no denormals, infinities or NaNs and rounds toward zero).
- **`include/ee.h`:** `EE_REGISTER`, `DMA_ADDRESS`, `EE_UNCACHED`, `EE_PHYSICAL` name where addresses enter, one place each to replace.
  `include/gsenv.h` has the GS double buffer as one record, `DBUFF` (0x230 bytes at `g_dbuff`).
- **`INCLUDE_ASM`** off `__mips__` expands to a typedef, so a whole file compiles with its unmatched functions absent.
- **`SLY2_ASM_LABEL("name")`** (`include/asmlabel.h`) names the symbol a declaration refers to (a rename, not code; Mach-O prefix
  handled). `CRef::Incref`, `Decref` and `operator=` use it. Use it in headers only: the port's stager leaves out a unit containing `asm`.
- **`config/us/host_aliases.tsv`** (`make host-aliases`, kept current by `make check`): 396 matched functions with gcc 2.95 names, split
  into base name, class and arguments; 386 have an unambiguous (class, base) pair. It covers those names only: a global renamed in
  `config/names/own_renames.tsv` carries its address there, which our link tools read (`scripts/tables.py`) and a port must too.
- **`config/us/calls.tsv`** (`make callgraph`, run by `make land`): static call graph, one row per caller (5,235 callers, 16,999
  edges): callee addresses (`xN` for N sites, `t` before a tail jump, a name when the split has no address) and an `indirect` count of
  `jalr` sites.
- **`layer` column** in `src/MANIFEST.tsv` and `config/matching/function_registry.tsv` (`scripts/layers.py`, `layers` in
  `config/us/categories.json`; `layer_modules` overrides single runs): 1,052 platform functions (200,864 bytes), 2,839 engine
  (530,548), 2,946 game (671,844). Approximate. Edit the table, not the column.
- **`config/us/pointer_tables.tsv`** (`make pointer-tables`, run by `make land`): 545 tables of function pointers, 10,783 entries,
  `stride` 4 (plain arrays) or 8 (g++ 2.95 `{delta, function}` slots). A measurement of the bytes: a stray word can make a short run, a
  null or mid-function slot splits a table. A port that maps retail's data rewrites each entry.

## Host notes from the port (2026-11-30 to 2026-12-05, issue 91)

### Constructor list

Retail's C runtime runs `D_002C85C0` before `main`: a count (210) and that many thunks, last to first (`RUN_CONSTRUCTOR_LIST`). A
host must run it itself. `config/us/constructor_list.tsv` (`scripts/constructor_list.py`; `make constructor-list-check`) says what each
entry does:

- 194 only create slot heaps and 4 only set up statics. `RegisterGlobalObject` (entry 210, runs first) fills the destructor table.
- 10 build objects, 6 of them storing a vtable (entries 71, 91, 127, 161, 174, 186). With `InitDynamicTextStatics` (187), seven need
  a typed object on a host.
- Entry 179 has no function: `src/sprbuf/SaveSprBuf_file.cpp` writes it as C++ global initialisers, so the port must not call a thunk.

### Views, globals and integers over pointers

Each table is a snapshot; regenerate it with its script's `--write`.

- **`*VIEW` structs** are retail's layout with 4-byte pointers, for sources in C; a host reads the wrong word. `view_headers.tsv`
  (`scripts/view_headers.py`): 18 views, 95 uses, 80 in C files. The fix is C++ over the class with `extern "C"`, then `make elf`.
- **Globals named inside another global** are separate objects on a host. `aliased_globals.tsv` (`scripts/aliased_globals.py`): 65
  pairs, 61 inside the world (`g_sw`), 3 in `g_clientdataMc`, 1 in `g_titlemenu`. Sources read the typed member where that matches,
  otherwise a host macro. A lower bound; one is still read as a separate global.
- **Suffixed names** (`g_sw_154E10`) have no definition on a host. `suffixed_globals.tsv` (`scripts/suffixed_globals.py`): 99 names,
  40 objects. The port defines each as an alias of its base.
- **Integer or local struct in one source, real type in another:** `global_views.tsv` (`scripts/scalar_pointer_globals.py`): 42 leads
  (29 scalar, 13 local). Each needs a check against retail.

### Menus, camera and factories

- **Menus** (`BusyMenu`, `MemcardMenu`, shop, job, gadget, title, 0x52D and pause menus, `EPSEL`) are real classes on a host:
  `include/menuhost.h` lists the shared slots and each constructor has a host branch that places a derived class with `new`.
  `tests/host/menu_slots.cpp` checks every slot. Storage must be `sizeof` the host class (`MENU` is 88 bytes, retail 0x40).
- **Not wired:** the gadget menu's slot 14 keeps `MENU`'s trapping default, though `GadgetMenu_SetDirection` is now C. `g_meter` and
  `g_hudlabel` still get their vtable as data, so a host leaves them unconstructed.
- **Camera manager:** `CM_Construct` has a host branch, `new (pcm) CM`; `include/cmhost.h` wires each policy class's slots, except
  `CPTN::Update` (retail's `UpdateCptn` also reads a time step in `$f12`). `src/new_100008/NewCm.c` still allocates 0x630: a host must
  allocate `sizeof(CM)`.
- **Class factories:** `NewFade` (class 0x74) is the worked example: a host branch places `FADEHOST : FADE`, whose slots come from
  `include/lohost.h` (`LOHOST_SLOTS`; FADE differs from the LO at slots 6, 7, 16, 19). `tests/host/lo_slots.cpp` checks all 48.
  `config/us/class_factories.tsv` (`make class-factories-check`) lists the 184 records of the class table (137 `plain`, 33 `chain`, 14
  without source).
- `LO`, `BASIC` and `MENU` virtuals have trapping bodies off `__mips__` (`SLY2_HOST_TRAP`): a slot nobody overrides crashes with its
  name instead of failing to link.

## On the port's side

For OpenThievius, or whichever repository hosts the Sly 2 port:

- **A Sly 2 game alongside Sly 1:** `games/sly2/game.json`, `port/game/sly2-us/` with its own `hostgen.json`, `libraries.tsv` and
  backfills, and a source setting for this checkout. As read on 2026-11-21 the tools, macros and paths were Sly 1 by name (`sly1.py`,
  `SLY1_*`, `OPENTHIEVIUS_SOURCE_SLY1`).
- **No text patches for Sly 2.** Host fixes come from header shims on the include path or go upstream here as same-bytes changes.
- **Route A, 64-bit**, for Sly 1 first (the section above).

## Licence and sourcing

- This repository is GPL-3.0-or-later; OpenThievius is AGPL-3.0-or-later. GPL-3.0 code may be combined into an AGPL-3.0 program
  (section 13 of each), so the port can build our source. The reverse is not true: code from the port does not come back here
  unless its authors license it GPL-compatibly.
- OpenThievius's sourcing policy allows its own and OpenRAC's work only; it would need to name this repository as a source.
- AGENTS.md "Rules" still holds here: nothing from the port's game research enters this repository without its licence permitting
  it and an entry in THIRD_PARTY_NOTICES.md.

## Open questions

- Do Sly 2's level loaders relocate raw blocks with 32-bit pointers, or read field by field? (Decides how much the extractor must
  convert under route A.)
- Exports in sly1-decomp's schema exactly, or ours with an adapter?
- Where reference C for blockers lives: the port's repository, or a `reference/` folder here?
