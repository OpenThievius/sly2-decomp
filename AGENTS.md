# Instructions for agents

For AI agents (Claude, Codex or others) and people working in this repository: the same rules bind both. Read this file whole before
changing anything. It holds the rules; each links to the page with the details, evidence and history. The conventions follow the sister
project [sly1-decomp](https://github.com/OpenThievius/sly1-decomp): keep it that way.

## What this repository is

sly2-decomp is a byte-matching decompilation of Sly 2: Band of Thieves (PS2, USA, `SCUS_973.16`). A function is **matched** when
`scripts/matching/try.py` scores it 0 **and** `make elf` still reproduces the retail image byte for byte. Matching is against the US
executable only; `make pal` (the end of `make land`) then says whether the same C reproduces PAL (`SCES_525.29`, results in `config/eu/`).

| Path | Holds |
| :--- | :--- |
| `src/` | matched C++, one unit per module, published by `make src`; whole files (`config/us/whole_files.tsv`) hold their functions in place |
| `nonmatching/` | best compiling source of each function still unmatched (in US, only permanent blockers), scores in `MANIFEST.tsv` |
| `include/` | shared headers for the matched code |
| `config/` | splat config, symbols, per-address compiler and flag lists; `config/matching/` the function status and levers; `config/eu/` PAL |
| `scripts/` | tools: `matching/`, `build/`, `names/`, `ghidra/` (`make help` lists the targets) |
| `docs/` | start at [docs/README.md](docs/README.md) |
| `work/`, `data/` | your executables, Ghidra projects, dumps, drafts: local only, never committed |

Where to read next: [docs/AGENT_WORKFLOW.md](docs/AGENT_WORKFLOW.md) to match a function from pick to land,
[docs/build/building.md](docs/build/building.md) to set up, [docs/contributing/matching.md](docs/contributing/matching.md) for the scorer
and the rulings, [docs/contributing/levers.md](docs/contributing/levers.md) for near misses,
[docs/contributing/lessons.md](docs/contributing/lessons.md) before touching the tools.

## Preservation first, a port second

Preservation is the priority; a later PC port is the second user ([docs/PRESERVATION_AND_PORT.md](docs/PRESERVATION_AND_PORT.md)). What helps
a port is **additive** (headers, typedefs, asserts, metadata, notes) and never changes matched bytes or what counts as matched.

- **Shared types over local ones.** Fixed-width typedefs live in `include/types.h` only. Use the type `include/` already has (`lo.h`, `so.h`,
  `dl.h`, `sw.h`, `po.h`, `jt.h`, ...; `ls include/`) and call its virtuals, not `vt->fn(obj + vt->delta)`. A missing field goes into the shared
  type (re-prove its users), not into a padded local copy. A local struct is fine while no shared one exists.
- **Host-neutral headers.** Every header compiles on a 64-bit host without `__mips__` (`make host-headers`): fixed-size pads, layout asserts
  under `__mips__` (`SLY2_SIZE_CHECK`, `SLY2_OFFSET_CHECK`).
- **Tie-break.** Of two wordings that both score 0 and follow the rules, land the typed one: a member over a cast offset, a virtual call over
  a hand-written vtable call, a shared type over a local one, a fixed-width typedef over a bare `long` (`make cleanup` warns).
- **Blockers get one line of semantics.** A worker that meets a permanent blocker says what it computes (`SKIP wall <semantics>`); the lead
  records it in `config/matching/function_status.tsv`, with PS2 FPU behaviour (no denormals, infinities or NaNs) where results depend on it.
- **No "equivalent C".** C that behaves like a function but does not reproduce its bytes is not a match: never in `src/` or the reports.

## PAL source

One source builds both versions (ruled 2026-12-26, as [sly1-decomp](https://github.com/OpenThievius/sly1-decomp)). `make pal` compiles each
file again with `-DVERSION_EU` and the same flags; where PAL's bytes differ, the file says so under that macro, at the smallest unit that
holds the difference. US is the default branch: it must stay byte-identical (`make elf`).

1. **A type** PAL lays out differently: fields under `#ifdef VERSION_EU` in the shared header, never a second PAL struct.
2. **A constant**: one name, defined per version, in the header that owns the quantity (`include/clock.h` `FRAME_SECONDS`), or at the top of
   the file when only that file reads it. A literal becomes an expression of the name only where both versions fold to exactly retail's value.
3. **A few lines**: `#ifdef VERSION_EU` / `#else` / `#endif` around whole statements, PAL's first.
4. **A whole function** that differs throughout: two full definitions under `#ifdef` / `#else`.

Test the macro alone (`#ifdef VERSION_EU`, `#ifndef VERSION_EU`): no `#elif`, no compound test. All matching rules apply to PAL's branch.

## Matching rules

- **A match is retail's bytes in a build that equals retail.** Not an object on its own, not a masked comparison, not a model's claim.
  Report exactly what you ran and what it printed, failures included.
- **Plain C++.** The test for every construct: allowed when the original source plausibly had it and it changes no behaviour; banned when its
  only purpose is to steer the compiler. So: no inline assembly in functions, no register pins, no artificial barriers, no `volatile` on
  ordinary data, no `do { } while (0)` outside a macro, no callee declared with a return type or arguments it does not have, no variable that
  exists only to move a register, no local that only holds a global's address so a constant does not fold, no padding array, invented type or
  filler member to size a frame (a gap is an unused local of a type the original plausibly declared; exceptions.md "Frames").
  `record.py` and `check_source.py` scan for these.
- **Named exceptions.** Each is allowed exactly as [docs/contributing/exceptions.md](docs/contributing/exceptions.md) "Allowed now" words it,
  and nowhere else; a new one needs the maintainer's ruling and a row there first.

  | Exception | Where | Marker on the line |
  | :--- | :--- | :--- |
  | Instructions GCC cannot emit (MMI, VU0 macro, lane moves, `sync`, `mfc0`, `$gp`), one instruction, or one short sequence that recurs across retail's functions, per shared helper | `include/ps2inline.h`, `vu0inline.h`, `vu0class.h` ([inline-asm-helpers.md](docs/build/inline-asm-helpers.md)) | none |
  | The one `Sqrt` helper (`sqrt.s`, `=&f`) | `include/ps2inline.h` | none |
  | `VectorHolderFromMemory`, `VectorHolderFromValue`, `VectorFromMemory`, input constraint `"rV"` | `include/vu0inline.h` | none |
  | Scheduling helpers `SchedulingBarrier`, `REGISTER_FENCE(_FLOAT)`: last resort, pilot closed at two sources | `include/ps2inline.h` ([fence-search.md](docs/toolchain/fence-search.md)) | `// fence-ok: <what it fixes>` |
  | Steered match: register pin, empty `asm volatile("")`, bare `do { } while (0)`, dead scalar store, unset local (a dead store into a vector or struct local is ordinary code: exceptions.md); only after the honest source reached the bound | any source | `// steered: <what it fixes>; honest best <N>` (listed in `config/matching/steered.tsv`, `make steered-check`) |
  | `volatile` on a register block or on data hardware, an interrupt handler or another thread writes (fixed addresses from `0x10000000` need no marker) | any source | `// volatile-ok: <reason>` |
  | Microprogram interface: one instruction naming one fixed VU register (a load, a store, a control register, `vcallms`, the `vnop` before it) | `include/vu0inline.h` helpers named for the register | none |
  | Fixed `$vf` register variables inside per-entry-point microprogram helpers (one instruction per `asm`) | `include/microprograms.h` only | none |
  | Fixed `$vf` register variables and the `vcallms`/`cfc2.i` statements of a microprogram's caller | `0x1D5808`, `0x1664A0`, `0x1684D0`, `0x22FAA0` only | `// vcallms-abi-ok: <that address> <reason>` |
  | The save-data member helper, which never reads `this` (US; PAL passes it) | `SAVEDATA` in `include/memcard.h` only | `// this-ok: <what it fixes>` |
  | Game data defined in C, typed, reproducing retail's bytes | any source | `// data-ok: typed from <reader>` past 64 words |

- **Permanent blockers stay assembly.** Remnants, hand-written code and frameless system or MMI functions (`config/us/blockers.tsv`,
  `make blockers`) are left out of the work queues and never matched with asm. Any other function that holds VU0, MMI or system instructions
  and has the compiler's frame (whatever their share), and any frameless VU0 leaf, is not a blocker but inline kind: compiled C with the
  shared helpers, counted as to-do (ruled 2026-12-22, sly1-decomp's rule). A frameless MMI function may be attempted with the shared helpers
  and counts as inline kind once matched (ruled 2026-12-24). The classification: [docs/build/vu0-mmi.md](docs/build/vu0-mmi.md).
- **Never attempt a walled function without an unlocking finding.** Before queueing, claiming or compiling, run
  `python3 scripts/matching/status.py show 0xADDR`. A row in `config/matching/function_status.tsv` gets no wave, worker or compile until a
  *finding* meets its `unlock` column: a lever measured against a control, or a toolchain change measured on two functions. Another wording
  or a stronger model is not a finding, and neither is an explanation read from the compiler's source until retail's compiler scores a lever
  with it ([docs/contributing/matching.md](docs/contributing/matching.md) "Reading the compiler's source"). A function that ends near after its bound gets a new row
  ([docs/contributing/function-status.md](docs/contributing/function-status.md)).
- **One flag set per source file, one assembler for all game code**, never per function or per attempt: SN's `ps2eeas` with the short-loop
  patch, Sony's toolchain for the SDK range (`config/us/sony_gcc29.txt`) with its delay-slot post-pass. Measure with
  `scripts/matching/assembler_probe.py` before changing either ([docs/TOOLCHAIN.md](docs/TOOLCHAIN.md)). The local source reconstructions of these compilers
  (`EE_SN_RECON`, `scripts/build/build_recon_compilers.sh`) are for dumps and reading, never the judge: retail's `cc1plus.exe` decides what matches.
- **Our own names and types.** Retail is stripped: every name is ours, chosen from what the code does. Keep each recovered name's source
  visible (`source:...`) and measure a new heuristic against a control before trusting it.
- **Bound.** Stop on a function after about ten compiles without getting closer; keep the attempt in `nonmatching/` with what still differs.

## Coordinating work

Reservations live in the pinned *Contributor coordination* issue, a noticeboard (`main` is authoritative):

- **One comment per contributor**, edited in place, listing only your own reservations (modules first, functions where a module is too big).
  Create it before matching or handing work to agents. Read the others first; someone else's scope is theirs: ask in a comment.
- **At most 500 unfinished functions per contributor**, across every branch, worktree and agent (local matches and open PRs count).
- A reservation ends when its functions reach `main` or you release them. Agents check their contributor's allowance before assigning work.

## Which model does what

Sort with `python3 scripts/list_functions.py --status asm --sort size` (nothing is open in US today). **Haiku** up to 400 bytes, many workers at once. **Sonnet** 401 to
1,000 bytes, Haiku's give-ups and near misses (one function per worker, the earlier attempt and its diff as the start). **Opus** over 1,000
bytes, complex functions, and leading (landing, full build, reports). Workers stop at the bound, write only in their own scratch folder, never
share a function (contiguous ones go to one worker), and never edit `src/`; only the lead lands. Every brief states these rules and the bound
([docs/contributing/matching.md](docs/contributing/matching.md) "Teams of workers").

## Rules

- **Derive the code ourselves; names and notes only from open licences.** Work from the retail executable of your own disc and public
  hardware documentation. Matched C is ours: no code from other decompilations or ports of this game and no third-party code, except
  [OpenThievius/sly1-decomp](https://github.com/OpenThievius/sly1-decomp) (AGPL-3.0) as a draft read from a local checkout in `work/`, never
  vendored. A draft still has to match; a file that keeps its code carries its AGPL notice and the commit body says
  `source:sly1-decomp <function>`. Names, symbol maps, types, offsets, splits and notes from another project only when its licence permits it
  (CC0, MIT, CC BY-SA, GPL-compatible) and it is listed in THIRD_PARTY_NOTICES.md before the material lands. A project with no licence is
  read-only: facts and ideas, nothing copied. Never Sony's SDK source, samples or headers, or leaked or NDA material, not even as a reference.
  One named exception (Theo, 2026-12-11): the public GPL sources of the compilers themselves, Sony's EE GCC 2.9 and the reconstruction of SN's
  2.95.3 build 1.36 ([docs/build/recon-compiler.md](docs/build/recon-compiler.md)), may be read and built locally under `work/ref/` to understand what
  the compiler does. They are tools: nothing from them is copied into `src/` or committed, and a name or lever taken from them says so
  (`source:recon-compiler <file>`) and still has to score 0 on retail's compiler.
- **Nothing from the prototype.** No code, data, symbol names, signatures, types, field names or file lists from any prototype build, and no
  tool that extracts them. When in doubt, treat it as copied and leave it out.
- **No proprietary material in the repository**: disc images, executables, Ghidra projects, raw decompiler output, disassembly, dumps, build
  output, compilers, SDK binaries or headers, links to toolchains. Not in a commit, branch or pull request. Keep `.gitignore` and
  `.git/info/exclude` as strict as they are.
- **Licence.** GPL-3.0-or-later; new source files start with `SPDX-License-Identifier: GPL-3.0-or-later`. **English** in everything.
- **Leave alone what you did not create**, including other people's uncommitted work.
- **The branch is `main`.** Its history is never rewritten or force-pushed. Stage files by name; hooks run on every commit (`--no-verify`
  only with the maintainer's say-so).
- **Run `make` with `PROGRESS=0`**: progress lines are for a person at a terminal.
- **Verify each change with `make verify`** (seconds for most changes; [docs/contributing/verifying.md](docs/contributing/verifying.md)). It
  proves that US and PAL objects are unchanged against `HEAD`, and exits non-zero on anything it cannot judge. **Before committing**,
  `make check` passes. **Once before a push**, run `make elf`, `make objdiff`, `make pal` and `make readme`, commit `progress/`, `config/eu/`
  and the README table (CI cannot rebuild them), then `make verify-prime`. After matching work, or when `make verify` refuses (build
  tooling, linker inputs, new or removed units), run them before committing (`make land` does). A function that stops reproducing PAL is a
  finding, not a blocker: say so in the commit body.

## Commits

[docs/contributing/commit-messages.md](docs/contributing/commit-messages.md), as in sly1-decomp and OpenRAC: Conventional Commits with a scope
(`feat(us): ...`), a lower-case summary of what is now true, no full stop; a prose body wrapped at 72 columns saying what changed, why, and
what you verified (commands and output, new matched counts). One logical change per commit, each leaving the checks green. No
`Co-authored-by:` or other AI attribution lines. Push and open pull requests only when asked.
