# Porting

What a native PC port of Sly 2 needs from this repository, what the Sly 1 port teaches, and who does what. The port itself lives
in another repository; this one stays a byte-matching decompilation ([PRESERVATION_AND_PORT.md](PRESERVATION_AND_PORT.md) "The
rule"). Our side of the work is in [ROADMAP.md](ROADMAP.md) items 4 and 7.

Written 2026-11-21 from a reading of OpenThievius's `wip/native-sly-port` branch (commit `612bc16`, AGPL-3.0-or-later) and a grep of
our `src/` and `include/`. Facts only: no code from that branch is copied here.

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
to a file and failing when the text drifts. None of it carries over to Sly 2. Its classes, and how many sites of each we have:

| Class | What breaks on a host | Sly 1 port's fix | Ours (rough grep, 2026-11-21) |
| :--- | :--- | :--- | :--- |
| Wrong prototypes | A callee declared with fewer or other arguments than retail passes: MIPS leaves them in registers, i386 does not | rewrite declarations and calls (`forward_*_arguments`) | 94 names with conflicting argument counts; about 295 more declared only as `()` in C |
| Aggregates by value | 128-bit matrices or vectors passed by value: caller and callee disagree on i386 | pass by reference (`normalize_*_abi`) | to measure |
| Missing returns | A non-void function falls off its end; the EE caller reads leftover `$v0` | supply the return | to measure (`-Wreturn-type`) |
| Uncached aliases | `ptr \| 0x20000000` is a valid EE address, a wild one on a host | strip the alias | 44 lines in 34 files (`0x20000000`, `0x30000000`) plus 7 scratchpad `0x70000000` |
| GCC 2.95 extensions | `>?`, `<?`, named return values | lower to plain C++ | 8 lines; 1 |
| Varargs | the formatter steps 8-byte EE argument slots | change the stride | 3 files, 12 lines |
| Alignment | `f32 x[4]` globals rely on retail's address for 16-byte alignment | add `aligned(16)` | to measure |
| Inline asm | `sync`, `mfc0`, VU0 in function bodies | replace each string | none in game code: one place, `ps2inline.h` and `vu0inline.h` |
| 64-bit `long` | `long` is 64 bits on the EE, 32 on i386 and Windows | ABI header | 642 lines of bare `long` |

The last-but-one row is where we are already ahead: the shared helpers are one header a port replaces. ROADMAP item 7 does the same
for the other rows.

## What is different for Sly 2

- **Real C++ classes.** Sly 2's objects use gcc 2.95's layout: the vtable pointer at +0xC after the root's fields, 8-byte slots
  holding a delta and a function. Our headers declare them as real `virtual`s (55 files). A host compiler puts the pointer at offset
  0 with its own slots, so every field offset of these classes moves and retail's vtables in data stop matching the code, even on a
  32-bit host (measured below). Under route A this only matters where code or data relies on retail's offsets.
- **Vectors by value** in 128-bit registers (`VECTOR` arguments and returns), the aggregates-by-value row above.
- **More assembly left.** 812 permanent blockers (VU0, MMI, COP0, hand-written, remnants) and the unmatched functions need host
  versions in the port. The Sly 1 port needed 334 backfills even at 100% matched. Our `nonmatching/` drafts compile and are a
  starting point for the unmatched ones, unverified; the blockers need the semantics lines of ROADMAP item 4.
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

## Measured: how far each source is from route A (2026-11-21)

`clang -fsyntax-only` over every unit of `src/`, once for i386 (4-byte pointers, the control) and once for x86-64, diagnostics
deduplicated by file and line; what appears only on x86-64 is the pointer-width debt. Plus source patterns no compiler flags. The
script is a scratch tool (not in the repository); the regular expressions are rough and can over- or under-count.

| | sly1-decomp `8f7a85a` | sly2-decomp `a08128db` |
| :--- | ---: | ---: |
| Units compiled | 574 | 4,707 |
| Code in C | 100% | 79.65% (812 blockers stay assembly) |
| Data defined in C | 99.97% | 33.99% |
| x86-64 only: pointer cast to a smaller integer | 842 sites, 77 files | 278 sites, 168 files |
| x86-64 only: integer cast to a pointer | 421, 72 | 224, 147 |
| x86-64 only: 64-bit value shortened to 32 | 46, 26 | 58, 39 |
| Layout checks failing on x86-64 | 223 of 293 | 313 of about 330 |
| Layout checks failing on a modern i386 compiler | 32 (4 headers) | 63 (`LO`, `SO`, `SLOTSO`, `SW`, `PO`, `STEPGUARD`: the vtable pointer moves to offset 0) |
| Reads at a raw offset `*(T *)(p + 0x..)` | 269 sites, 76 files | 1,594 sites, 465 files |
| Pointers read at a raw offset `*(T **)(p + 0x..)` | 32, 13 | 386, 200 |
| Addresses cast to `int`/`u32` | 411, 110 | 220, 159 |
| Uncached or scratchpad aliases | 82, 33 | 56, 37 |
| An integer type for "holds an address" | `sptr`/`uptr` (include/common.h) | none (`sptr`/`uptr` added after this measurement, ROADMAP item 7) |

Our layout checks only compile for the PS2 (`#if defined(__mips__)`); they were measured with `offsetof` in a scratch copy of
`include/`. Not counted anywhere: `int` fields and padding that hold pointers without a cast, which no compiler sees.

What the numbers say:

- **A failing layout check is not the cost.** Under route A every type takes the host's layout; that only breaks code or data that
  assumes retail's offsets. The cost is the rows below it: raw-offset reads, addresses in integers, and data still in assembly
  (its pointers are 32-bit words at retail's addresses).
- **Sly 1 is close to route A.** Its code and data are in C, about 1,300 compiler-flagged sites and 269 raw-offset reads remain,
  and sly1-decomp already prepared for it: `sptr`/`uptr` ("a port to 64-bit pointers changes only those two lines", its
  docs/PORTING.md) and `tools/modern_check.py`, which keeps a modern compiler's errors from coming back.
- **Sly 2 is further.** Fewer compiler-flagged casts, but six times the raw-offset reads, twelve times the pointer reads at an
  offset, two thirds of the data still assembly, and the 812 blockers.
- **The 32-bit shortcut does not hold for Sly 2's classes.** Even a modern 32-bit compiler moves the vtable pointer of 63 checked
  fields: retail's layout survives only with gcc 2.95's ABI.

## Recommended route: A, for both games

- **Sly 1, now.** The OpenThievius pipeline already compiles the decompiled source directly; going from i386 to x86-64 continues it:
  fix the flagged sites (mostly by typing them `sptr`/`uptr` or as real pointers), drop the mapping of retail's data, and the
  32-bit-only parts (the fixed mapping, the freestanding Linux launcher) go. Route B would mean dropping that pipeline for a tool
  that cannot read its C++.
- **Sly 2, as the roadmap gets there.** Route A's prerequisites are this repository's ROADMAP items 1 (shared types: members instead
  of raw offsets), 3 (data from C) and 7 (host-portable source), all of which keep the bytes. With classes compiled natively and
  nothing reading them at retail's offsets, the `virtual` layout question goes away.
- **What route A cannot avoid:** host versions of every blocker and inline helper, and assets converted at extraction where the game
  loads disc data containing 32-bit pointers (not yet checked: whether Sly 2's level loaders read field by field or relocate raw
  blocks).

## On our side

In ROADMAP order; each keeps `make elf` byte for byte.

1. **Shared types** (item 1): one definition per class, so a port fixes a layout once.
2. **Port-facing metadata** (item 4): a layer column (platform against game), exports in sly1-decomp's schema
   (`config/us/functions.tsv`, `c_data.tsv`, symbols, class tree, vtable layouts, struct offsets), the addresses of every table of
   function pointers in data, and one line of semantics per blocker and per shared helper.
3. **Host-portable source** (item 7): one prototype per function, named forms for EE-only idioms, typed vector globals, `s64`/`s32`
   for bare `long`, members instead of raw offsets, `sptr`/`uptr` for addresses kept in integers, and the host syntax
   check that reports them.
4. **Layout asserts** in the headers ([PRESERVATION_AND_PORT.md](PRESERVATION_AND_PORT.md) item 3): on a host build they list
   every type that moves.

## What this repository gives a port (2026-11-29)

From the porting team's first compile of Sly 2's plain C on an x86-64 host (clang, no `__mips__`), measured again here: 3,690 of 3,992
sources and 173 of 173 host-checkable headers compile, first error only. Everything below is additive: no matched byte, score or count moved.

- **`include/` compiles on a host.** `make host-headers` (part of `make check`; `scripts/check_host_syntax.py --headers`) compiles every
  header on its own. Fixed: `SRC_DAMAGE`'s pad was `0x184 - sizeof(SO)` (180 of the team's 337 failing files; it is `0x34` now, with the
  offset asserted under `__mips__`), `mpeg.h`'s size asserts were not gated, `lo.h`'s check macros did not exist on a host. Rule from now on:
  a pad is a fixed size, never computed from `sizeof` of a type that holds pointers. The headers that cannot compile on a host by design (the
  `*view.h` C views, the three inline-assembly helper headers) are listed in the script.
- **`config/us/host_syntax.tsv`** (`make host-syntax`, report only): every source, `ok` or `fail` with its first host error. What is left is
  the port's: MIPS inline assembly (128 files: `"=f"`, `"=j"` constraints in the shared helpers and their users) and pointer casts to a
  smaller integer (150 files). Changing them would move matched bytes; a port replaces the helper headers and shims the casts.
- **One `Sqrt`.** The `sqrt.s` helper was copied into 14 files under six names; `include/ps2inline.h` holds the one definition now (the
  15 functions that used a copy still score 0). Each shared helper's `Computes:` line says what a host body must do.
- **`config/us/calls.tsv`** (`make callgraph`, run by `make land`): the static call graph, one row per caller: its callees as hex addresses
  (`xN` for N sites, a `t` before a tail jump out of the function, a name when the split has no address for it) and an `indirect` column
  counting its `jalr` sites (virtual calls, callbacks: no static callee). 17,794 edges from 5,235 functions. With `config/us/blockers.tsv` it
  says which functions link without a blocker.
- **A `layer` column** in `src/MANIFEST.tsv` and `config/matching/function_registry.tsv` (every function): `platform` (the SDK range, GS, VIF
  and DMA, memory card, pad, rumble, sound), `game` (player, objects, UI, camera) or `engine` (the rest). From the module a function sits in
  (`scripts/layers.py`, `layers` in `config/us/categories.json`), so approximate: a module run can mix files, so `layer_modules` overrides single
  runs (`mpeg+memcard`, which holds Murray and the stage switches, is `game`) and a Sly 2-only run behind a platform run is `engine`. `python3 scripts/layers.py` prints the split: 1,048 platform functions (201,104
  bytes), 2,836 engine (530,936), 2,947 game (672,568), 2026-12-06. Edit the table, not the column.
- **`config/us/pointer_tables.tsv`** (`make pointer-tables`, run by `make land`): every table of function pointers in the data, found by
  scanning the image for runs of words that are function starts: `stride` 4 for plain arrays (callbacks, Splice bindings), 8 for g++ 2.95
  vtable slots (`{delta, function}`), then the entry addresses in order. A port that maps retail's data at its PS2 addresses rewrites each
  one. A measurement of the bytes, not a typed table: a stray word equal to a function start makes a short run, a table with a null or
  mid-function slot is split. 545 tables, 10,783 entries (2026-12-06).

## What changed for the port since then (2026-11-30)

From the port team's findings after #87 and #88 (OpenThievius PR #3), measured with its `address_tables.py` and `width_debt.py` against this
checkout. Everything is source-only: `make elf` is the retail image byte for byte (sha1 `de2af92a`), matched functions 5,820.

- **Addresses held as numbers: 118 to 22.** Every table entry and cast that names something is symbolic: the font table `D_002BE320` points
  at the `FONTD` of two `STATICFONT` blocks, the episode and replay tables at their `MOVIE` records, libpad's state names at `PADSTRINGS`,
  the libc state at `LIBCDATA`, the language names at `LOCALESTRINGS`, function addresses use their `func_` names (a code address inside a
  function is `function + offset`). The 22 left are round numbers (sizes), which `address_tables.py` lists as `round`. A name whose bytes no
  data piece defines yet stays an `extern` (three 8-byte strings at 0x2A7988..0x2A7998, the `B_` objects in .bss).
- **`include/ee.h`** has `EE_PHYSICAL(address)` besides `EE_REGISTER`, `DMA_ADDRESS` and `EE_UNCACHED`: the 28-bit mask retail applies before a DMA
  register, tag or transfer call (22 sites in 15 files) and the open-coded `| 0x20000000` of the CD and IOP handshake functions use them.
  A host redefines each in one place; the sites that keep an address in an `unsigned` field (`SPRBUF`, `DMAS_213300`'s `base`) are still typed
  `unsigned`.
- **The GS double buffer is one record**, `DBUFF` in `include/gsenv.h` (0x230 bytes at `B_002DEB80`): `B_002DEBD0`, `B_002DEBE0`, `B_002DECC0` and
  `g_2decd0` are `tag0`, `env0`, `env0.tagNext` and `env0 + 1`. `DRAWENV` keeps its 0xF0 stride because the code steps from one environment to
  the other with `+ 1` and `- 1`.
- **Names the port had to patch around:** `FillScreenRect__FP4RGBAP4GIFSffff` and `GTrunc__Ff` are defined under their retail names, the two stale
  `AddPrimPack` declarations take `u64`, `sceDmaReset` reads `D_002AB380`, `SetBoolRef` and `SetIntRef` are `static inline`, and the four
  `new_100008` units whose function was `T` carry their retail names.
- **`link_image.py` provides the address of a name that only our C sources reference.** A typed table that points into a rodata piece with no
  splat label linked to 0 before; a host never sees this (it has no linker script), a new table into rodata does.
- **Still open for the port:** `sceGsSetDefDispEnv` and `sceGsSetDefClear` (near-miss drafts; the port stages them), the 60 units that cast a pointer
  to an int (`width_debt.py --game sly2`: 502 pointer-wide code sites in 249 files; the graphics path first), `g_2dded0` (every plain `extern` of it is C linkage now, but about 30 local type spellings remain and
  the whole-file generator's suffixed aliases such as `g_2dded0_1EE6D8` have no definition on a host; `B_003D4A60` is one `SAVEDATA` in `gamesave.h`), `TriggerRumbleRumpat` (overloads differing in return type), and data definitions for the first frames (the allocator's state first).

## Host symbols (2026-11-30, after issue 91)

Measured with `port/tools/link_report.py` against this checkout: the whole game stopped at `_ZN4CRef6DecrefEv`, `_Z20RefSetArgsFromSpliceiP4CRefPKvz` and
`_ZN4CRefaSERKS_` (563, 435 and 48 units). All three functions were matched already; the host just had no definition under the name a call
reaches. Nothing in retail's bytes changed (`make elf` is byte for byte), and nothing here asks the port to guess.

- **`SLY2_ASM_LABEL("name")` (`include/asmlabel.h`)** names the symbol a declaration refers to. `CRef::Incref`, `Decref` and `operator=` carry the labels
  `CRef_AddRef`, `CRef_Destruct` and `__as__4CRefRC4CRef` (`include/cref.h`), so a member call reaches the C function that defines it. The 436
  bindings that declared `RefSetArgsFromSplice` themselves include `include/refsplice.h`, which declares it under the definition's name. The label is
  written with `__USER_LABEL_PREFIX__` (empty on ELF and on the PS2 compiler, `_` on Mach-O), because a compiler takes an asm label verbatim and the
  definition of a C function gets the prefix. It is a rename, not code. Use it in headers: the stager leaves out a unit that contains the word `asm`
  (the macro's name, with capitals, does not count).
- **`config/us/host_aliases.tsv`** (`make host-aliases`, kept current by `make check`): every matched function whose retail name is the gcc 2.95 one,
  split into base name, class and argument encoding, with a flag for whether the (class, base) pair is unambiguous. It is what a call by a host name
  (`_Z6CopyAbPvS_j`, `_ZN18CBinaryInputStream7U16ReadEv`) needs to find a definition named `CopyAb__FPvT0Ui` or `U16Read__18CBinaryInputStream`:
  479 functions, 473 unambiguous. It is derived from names only.
- **Pointers held as `int`:** `AddCode` takes its list as `void *` and `func_001FD028` returns the bank as `s32 *`.

## The constructor list on a host (2026-12-01, issue 91)

Retail's C runtime runs `D_002C85C0` before `main`: a count (210) and that many thunks, run from the last to the first (`RUN_CONSTRUCTOR_LIST`). A host
calls `main` directly, so none of it runs unless the port runs the list. `config/us/constructor_list.tsv` (made by `scripts/constructor_list.py` from the
list's data file, the call graph and `src/`; `make constructor-list-check` keeps it current) says what each entry does:

- **194 only create slot heaps** (`CreateSlotheapSwAlign`, `InitDl`) and **4 also clear static buffers** (`memset`, `InitArena`): no object with a vtable,
  safe to run as they are. `RegisterGlobalObject` (entry 210, the one that runs first) fills the destructor table.
- **10 build objects** (`kind constructs`), and **6 of them store a vtable**: the camera manager (`CM_Construct`, entry 71), `GIFS` and `VIFS` (real C++
  constructors, entry 91: this is what builds `B_002DEA00` and `g_2dea28`), the memory card and busy menus (entry 127), the five menus of `StaticInitMenus`
  (entry 161, with the three `OBJ` globals that get their vtable as data), the sound system (`func_001FCD38`, entry 174) and `Sw_Construct` (entry 186).
  `InitDynamicTextStatics` (entry 187, `kind statics`) stores one too, so seven entries in all need a typed object on a host. The other four
  (`InitStaticBitmapA/B`, `CGc_Construct`, `InitWipe`) store none.
- **Entry 179 has no function**: `src/sprbuf/SaveSprBuf_file.cpp` writes the static initializer as the globals' own C++ initialisers, so a host's own
  static initialisation runs it. The port must not call a thunk for it.

`func_0022B5C0` and `func_0022B700` (entry 206) are C, not assembly: `InitWipe` is the `bevy_gfx_screen_22b050` the old draft called by retail's address, and
it is called directly now. `StartupJmt__Fv` took the collector's screen list as an `int`; it takes a `DL *`, which was the fault on a host.

### Flat views and unmatched functions on a host (2026-12-01, issue 91)

- **`*VIEW` structs.** A flat view (`SWVIEW`, `JTVIEW`, `MENUVIEW`...) is retail's layout with 4-byte pointers, for sources written in C; on a host it reads
  the wrong word of the object. `config/us/view_headers.tsv` (made by `scripts/view_headers.py`, a snapshot: regenerate it with `--write`) lists the 18
  views, the header that defines each, the class it stands for and the sources that name it: 97 uses in all, 84 of them in C files (`STEPGUARDVIEW` 29,
  `JTVIEW` 17, `MENUVIEW` 10, `SOVIEW` 8, `STEPVIEW` 8). The fix is the sources as C++ over the class, with `extern "C"` and one `make elf`; the 17 readers of
  `SWVIEW` were done that way, and `QueueSwCallbackOnce` (a C source that must stay C on MIPS) takes the queue's head from `PcbFirstSw`, a host-only accessor.
- **`INCLUDE_ASM`.** Off `__mips__` it expands to a typedef, not to assembler text: a whole file with unmatched functions compiles on a host with those
  functions absent (`InitEmitb_file.cpp` has 11, so its explosion records and `expl__static_initialization_and_destruction_0` are now reachable).

### The menus as real classes (2026-12-01, issue 91)

The menus store retail's vtable by hand into a flat view, so a host object has no virtual dispatch and its fields sit at retail's offsets. All six are real
classes on a host now: `BusyMenu` and `MemcardMenu` (entry 127, the port's stop in `BusyMenu_Update`), and `ShopMenu`, `JobMenu`, `GadgetMenu`, `TitleMenu` and the
0x52D menu (`func_001DD648`) of `StaticInitMenus` (entry 161).

- **The classes are typed.** `GADGETMENU` and `MEMCARDMENU` are `MENU` subclasses (the flat structs and `MENUOBJECT`, which was a `BLOT`, are gone); `SHOPMENU` and `JOBMENU` already were.
  The base layer is typed over `MENU`: `Menu_Construct`, `Menu_ResetState`, `Menu_SetDialog`, `Menu_PostLoad`, `CGc_PushScreen`/`CGc_PopScreen` (they took the menu as an
  `s32`, which truncates a host pointer), `Menu52D_SetDirection`, `TitleMenu_SetDirection`, `MemcardMenu_SetDir`, `JobMenu_InitPage`, and the gadget and memory card functions.
  `Menu_ResetState` and `JobMenu_InitPage` keep retail's offsets on MIPS (with members gcc 2.95 hoists a load of `g_2ddf0c`: 6 and 8 words off) and use the typed members on a
  host. `Menu_Reset` is `extern "C"`: the C pass-throughs call it by that name. `Menu_PostLoad()` and `Menu_Reset()` called with no argument (retail leaves it in `$a0`)
  take the menu on a host.
- **`include/menuhost.h`** (off `__mips__` only) lists the ten slots every menu's retail table shares (1 to 6 and 8 to 11) as `HOST_MENU_SHARED_SLOTS`. Each menu's constructor has a host
  branch: a class that derives from the menu, lists those and overrides slots 7 (Update), 12 (PostLoad), 13 (Reset) and 14 (SetDirection), placed in the global's storage with `new`.
  The compiler emits its vtable and each slot calls the function retail's table holds at that index, with the object as `this`. **Slot 14 of the gadget menu is
  `GadgetMenu_SetDirection`, a VU0 function that stays assembly: it keeps `MENU`'s trapping default.**
- **Sizes.** A host `MENU` is 88 bytes (retail's is 0x40) and the derived menus grow with it: the storage behind each menu global must be `sizeof` of the host class
  (the constructors take the object, they do not allocate).
- **`BASIC` and `MENU` virtuals** have trapping inline bodies off `__mips__` (`SLY2_HOST_TRAP` in `lo.h`), so a host class that derives from them can emit a vtable: a slot nobody
  overrides crashes with its name in the backtrace instead of failing to link. The MIPS declarations are unchanged.
- **`tests/host/menu_slots.cpp`** builds the six host branches with clang and checks that every slot of each menu reaches the right function with the object as `this`.

The pause menu (part 4) is a real class too: `PAUSEMENU` is a `BASIC` subclass with its five virtuals (Update, Slot8, Freeze, Show, Hide), its pages hold `BLOT *`, and
`PauseMenu_SetState` and `PauseMenu_Update` call the blots' select and hide slots and the menu's own two as virtuals instead of through hand-written vtable words (each of the
28 sources scored 0 against retail, the 270- and 297-instruction ones included). `EPSEL` (the episode-select object, which read the same `PAUSEBLOTVT`) is a `BLOT` subclass.
`StaticInitMenus` builds the pause menu on a host with `new` (its class lists `HOST_BASIC_SLOTS` and the five overrides), and `NewEmitter` returns the emitter.

Not host-safe yet: the two other `OBJ` globals of `StaticInitMenus` are still plain records that get their vtable as data, so a host leaves them unconstructed (a null vptr):
`B_003D9E80` is a meter (`D_002D8668`, `UpdateMeter`, two vtable halves: multiple inheritance) and `B_003DA0C0` a plain `BASIC` (`D_002CA490`, slot 6 `func_001143B0`).

### Globals named inside another global (2026-12-01, issue 91)

At retail an address inside an object has no name of its own; splat gave one to every address the code touches, so a word could be a global of its own in one source and a
member of a struct in another. On a host each name is its own object. `config/us/aliased_globals.tsv` (`scripts/aliased_globals.py`; a snapshot, regenerate it with `--write`) lists
every such pair found in `src/` (container, alias, offset, the sources that name the alias, and the sources that reach it through a host macro): 61 rows, 57 of them words of the world
(`B_003DD490`: slot heaps, lists and counters named one by one). It is a lower bound: a container whose size the source does not show is not listed.

Fixed: the thread ids (`THREADIDS`, `include/threadids.h`: `StartupFrame` started the render thread with the id of a variable nobody had written, which is why `FrameRenderLoop` never
ran), the clock (`g_2ddf0c`, `g_2dded4` and `B_FLT_002DDEE0` are `g_2dded0.tReal`, `.dt` and `.field_0x10`: 22 sources and 7 whole files), the pause menu's pages (`B_003D9ED0.apage[depth - 1]`),
the memory card menu's state and phase, the shop and job menu words and the memory card's state, and (2026-12-02) every word of the world (`B_003DD490`), the camera manager's two words
(`B_002DDF40`: `field_0x14`, `mat`), `g_2deb74` (`g_2deb70[1]`) and the SDK's `B_00443844`.

Two forms, by what the compiler does. Where the typed member scores 0 and keeps the image (60 per-function sources, 31 small C sources now C++ over `SW`, with `extern "C"`), the source reads
`B_003DD490.slotheapAct`. Where gcc 2.95 schedules the typed access differently (23 per-function sources, the 29 whole files, `sceMcGetInfo`, `shdanim_sm_1ef850`), the source keeps retail's
wording on MIPS and a host reads the member through a macro (`#ifdef __mips__ extern DL B_003E1444; #else #define B_003E1444 (B_003DD490.dlStepguard) #endif`): the bytes are untouched,
and the host gets one object. The table lists those apart (`host_macro_sources`). `UpdateVjoy` reads `g_2ddfa0` through a host macro too (its 16-byte-aligned `MATRIX3` is not sly2.h's, so cm.h comes in with that name renamed on a host). Left: the three words of `sceMcGetInfo`'s `B_00450880` (a host macro on `B_00450880[10..12]`: the array form scores 25 on MIPS).

`config/us/suffixed_globals.tsv` (`scripts/suffixed_globals.py`, a snapshot) lists the other half of the same problem: 102 names a source spells with a file address after the retail name
(`B_003DD490_154E10`, the world as the file at 0x154E10 declares it), 40 objects. At retail the linker puts every spelling at one address; on a host a suffixed name has no definition, or is an
object of its own. The port defines each row as an alias of its base name; every base is declared by some source.

### The camera manager as one layout (2026-12-04, issue 91)

`CM_Construct` was C over `cplcy.h`'s flat view of `CM` (vtable at 0xC, fixed pads), while everything else reads `cm.h`'s C++ `CM : BASIC`. On a host the two disagree
(`cpman` at 944 and at 1104, the vtable at 24 and at 0), so the constructor filled a view and `SetCmPolicy` read the zeroed class. `CM_Construct` is C++ now
(`extern "C"`, scores 0 as before): its MIPS branch stores retail's table by hand through `BASICVIEW` and `CPLCYVIEW` (`cplcy.h`, MIPS only) and calls the init
functions; its host branch is `new (pcm) CM`, which constructs every policy member as its real class. The nine init functions (`InitCpman`, `InitCptn`, `InitCplook`,
`InitCplcyCamobj`, `func_00151208`, `func_00151610`, `func_00150728`, `func_001518C8`, `InitCplcy`) have no other caller and are not called on a host.
- **Virtuals.** Off `__mips__` every policy class overrides the slots its retail table fills (`include/cmhost.h`, `CPHOST_SLOTS_<CLASS>` in each class of `cplcy.h`): the base
  `CPLCY` and `cpman` are D_002CD528, and `CPATTACH` (new, `cm.h`'s `cpattach`, no fields), `CPPOLICY`, `CPCLOSE`, `K30CAM`, `CPLOOK`, `CPLOOKAT`, `CPTN` and `CPLCYCAMOBJ`
  list their own activate, deactivate and update (`K30CAM` and `CPLOOK` also reset). Each body calls the retail function with the object first and the virtual's arguments after
  it, through an alias bound by an asm label (`host_<name>`, so a source that declares the name with another signature still compiles). The MIPS declarations are unchanged.
  Left as the trapping default: `CPTN::Update` (retail's `UpdateCptn` also reads a time step in `$f12` that the virtual does not pass). Several targets are still assembly
  or unmatched (`UpdateCpattach`, the looks and policy updates, `ActivateCplook`...): they link once the port supplies them.
- **Size.** A host `CM` is not 0x630: `func_00112da8` allocates `__builtin_new(0x630)` and calls `CM_Construct` on it, so a host must allocate `sizeof(CM)` there. It is C
  and stays so on MIPS.

### Class factories as real classes: FADE (2026-12-05, issue 91)

Same split as the camera manager, on the class table's factories: `func_00112970` (class 0x74, `FADE`) built retail's object (`__builtin_new(0x70)`, the vtable stored at 0xC), and
`PloNew` then called `plo->Init()` through the C++ `LO`, whose vptr is at offset 0 and was never set (a jump to address 0).

- **Host branch.** Off `__mips__` the factory places a `FADEHOST : FADE` in zeroed storage of `sizeof(FADEHOST)`; the MIPS code is unchanged.
- **Slots.** `include/lohost.h` has `LOHOST_SLOTS(slot6, slot7, slot16, slot19)`: all 48 virtuals of an LO, each calling the function retail's table holds at that index with the object
  first and the virtual's own arguments after it (asm-label aliases through `SLY2_ASM_LABEL`, as in `cmhost.h`). `LOHOST_SLOTS_FADE` names FADE's four differences from the LO's own table
  `D_002D3540`: slot 6 `func_00114150`, 7 `InitFade`, 16 `UpdateFade`, 19 `DrawFade`. A class whose table differs elsewhere needs another parameter or its own override after the macro.
- **`LO`'s virtuals** have trapping inline bodies off `__mips__` (`SLY2_HOST_TRAP`, as `BASIC`'s), so a derived class can emit a vtable; a slot nobody overrides crashes with its name.
- **`InitFade` and `UpdateFade`** called `InitLo()` and `UpdateLo()` without the object (retail leaves it in `$a0`); a host branch passes it.
- **Test.** `tests/host/lo_slots.cpp` (`HostLoSlotsTests`) builds the factory's host branch with clang and calls all 48 slots against stubs: each reaches the retail function of FADE's table, with the object as `this`.
- **Worklist.** `config/us/class_factories.tsv` (`scripts/class_factories.py`, `make class-factories-check`) lists all 184 records of the class table: factory, source, shape (136 plain, 34 chain, 14 no source) and,
  for the plain ones, the slots where the stored vtable differs from the LO's. 16 differ in four slots or fewer (FADE, class 116, is one: 6 7 16 19). What is missing to wire them is each class's real
  struct: the table has the size, not the name, so a class is taken up when the port's run reaches it.
- **Next.** About 25 other factories have this plain shape (a class from `__builtin_new(size)`, the vtable and a few fields stored by hand): each is a host class over its real header plus `LOHOST_SLOTS` and its own
  differences. About 160 chain constructors through the `NEWSO` and `NEWSUB30` views and need the camera manager's treatment (the real class, placement `new`). `LO_SetCloneId` is a draft in `nonmatching/`
  (staging takes it from there); several slot functions are assembly or unmatched and link once the port supplies them.

### Integers and local structs over pointers (2026-12-02, issue 91)

Two more splits that 4-byte pointers hide. The DMA channels `B_002DE590` and `g_2de594` to `g_2de5a0` were `int` in five sources, so `FrameRenderLoop` passed half an address to the DMA send:
they are `DMACHANNEL *` (`include/dmachans.h`). `func_001B2940` stored the movie thread's semaphore through a local `MPEGSTATE` at the fixed offset 0x23C, while `CMpeg::sema` is at
0x268 on a host (pointers in `CMpeg`): it is `CMpeg` now. `config/us/global_views.tsv` (`scripts/scalar_pointer_globals.py`, a snapshot) lists the leads: globals declared as an integer in one source and a pointer in another, and globals
read through a source's own struct in one and a type of `include/` in another. A row is a lead (an integer whose address is only taken is harmless), each needs its own check against retail.
Worked through (2026-12-02): the pair, frame, var, proc and sidebag heap resets, the shader table (`PshdFromIndex` returns `SHD *`), the level table, `FIsCurrentJob` and `FIsCurrentTask`,
the gadget menu's focus compare, the focus globals `g_2e1e40`, `g_2f7900`, `g_2dd5bc` and the hub, `g_2deb4c`, `AddSensorLo`'s caller, and the camera manager's local views (`CM`'s `mat`, `cplook` and `k30cam` in place of fixed offsets). Also (second pass): `RefGetGameSaveValue` and `RefSetGameSaveValue` are typed
(`CRef` returned through the caller's slot, `SAVEPATH *`, `SAVEDATA *`: they cast their arguments through `s32` before), so the save-path globals (`B_003E0FAC`, `B_003E0FB0`, `B_003E0FE4`,
`B_003E0FD8`) are pointers on MIPS too and the host macros that read half of one are gone; `CRef_ConstructBasic`'s two callers and `RefOpStartSound`; `DIFFICULTY`'s save paths; `TEX`'s tables
are `BMP **` and `CLUT **` (shd.h; `LoadTexFromBrx` allocates `sizeof(BMP *)` an entry); `CcluesFound`, `PpathFindBootyOid` and `ResetSaveKeepingOptions` read `SW::savevars` and the save-path
members instead of a local view of the world; `LoadingLogoThread` reads `VIFS` and `FRM` on a host (a host branch: the typed form scores 8). Left: the local views of `DMAS` in `DrawBlotMovie`
(it sets the uncached bit of PS2 addresses, which a host drops), `ACT`, `GADGETDEF`, `EMITPARAMS`, `PADPORT` (the SDK's), `JOY`, `SAVE` in `GetTitlePromptText`, and the remaining integers passed as
pointers (`scripts/scalar_pointer_globals.py` lists them). The port's stops will say which of these run first; each is a signature or a view to type, then one `make elf`.

## On the port's side

For OpenThievius, or whichever repository hosts the Sly 2 port:

- **A Sly 2 game alongside Sly 1:** `games/sly2/game.json`, `port/game/sly2-us/` with its own `hostgen.json`, `libraries.tsv` and
  backfills, and a source setting for this checkout. Today the tools, macros and paths are Sly 1 by name (`sly1.py`, `SLY1_*`,
  `OPENTHIEVIUS_SOURCE_SLY1`).
- **No text patches for Sly 2.** Host fixes come from header shims on the include path or go upstream here as same-bytes changes.
- **Host versions of `ps2inline.h` and `vu0inline.h`**, picked by include-path order, one host body per helper.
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
- Do we add `sptr`/`uptr` to `include/types.h`, as sly1-decomp did?
- Exports in sly1-decomp's schema exactly, or ours with an adapter?
- Where reference C for blockers lives: the port's repository, or a `reference/` folder here?
