# How matching work runs

The whole procedure, for people and AI agents alike. [AGENTS.md](../AGENTS.md) has the rules; this page has the steps, in the shape of
sly1-decomp's workflow with this repository's tools. Fixes that usually move the bytes: [contributing/levers.md](contributing/levers.md).

Every counted US function has matched since 2026-12-25. The same steps apply to what is left: a plainer form for a `// steered:`
match (`config/matching/steered.tsv`), a PAL difference (`config/eu/function_diff.tsv`; [AGENTS.md](../AGENTS.md) "PAL source") and
any change to a matched source.

## The parts

| Tool | What it does |
| :--- | :--- |
| `python3 scripts/list_functions.py --status asm --sort size` | Functions by status, with size and module (needs `make report`); permanent blockers are left out (`--blockers` shows them) |
| `python3 scripts/matching/try.py ADDRESS FILE.cpp` | Compiles one source with its flags and compares one function with retail: `score 0`, or a side-by-side diff |
| `make elf` | The full build: every matched function of `src/` linked in, then `PASS: reconstructed image matches retail` (the gate) |
| `make unit UNIT=<module>` | Do the matched functions of a module still link from C? |
| `make pal` | The matched C checked at its PAL counterpart; writes `config/eu/` and `progress/eu/report.json` |
| `make objdiff`, `make readme` | The ByteMatch report `progress/us/report.json` and the README table |
| `python3 scripts/matching/permute.py ADDRESS FILE.cpp --write` | Tries other orders of independent statements, keeps the best score |
| `make check` | The CI checks locally, plus ruff, shellcheck and the link check |

Run everything from the repository root, and `make` with `PROGRESS=0`.

## 1. Coordinate

Before you start, and before you hand work to agents: read the pinned *Contributor coordination* issue, make sure you have exactly one
comment, and reserve what you will work on ([AGENTS.md](../AGENTS.md#coordinating-work)). At most 500 unfinished functions per
contributor, all agents included.

## 2. Pick

For a PAL difference or a steered match, take the function and its current source in `src/`; the changed source must score 0 again.

A wave (for near misses, none open in US today): `python3 scripts/matching/claim.py init W1 --near 2` queues every open function whose best draft scores 1 to 2 (from the
registry, blockers left out); `take` hands a worker the draft with its diff under the current toolchain. A worker sends its final message only after `claim.py done WAVE ID N` prints `DONE` (N functions claimed or the queue empty); `status` and `land` warn when logged runs were made under another toolchain. A run logged under another toolchain
is ignored, so a switch of assembler never leaves stale results behind.

Sort by size and match by tier (Haiku up to 400 bytes, Sonnet 401 to 1,000 and what Haiku gave up on, Opus above that and near misses).
Permanent blockers (`config/us/blockers.tsv`) are left out of the list and the queues and stay assembly. A framed function or a frameless
VU0 leaf with VU0, MMI or system instructions is compiled C with the shared helpers
([build/inline-asm-helpers.md](build/inline-asm-helpers.md) "No cutoff"). A worker stops at its bound (about ten compiles) and hands its best attempt up a tier.

## 3. Write C++ until the score is 0

The game is C++ built by SN Systems' GCC 2.95.3 and assembled by SN's `ps2eeas` ([TOOLCHAIN.md](TOOLCHAIN.md)). For each function:

1. Read its disassembly (`build/splat/asm/`, git-ignored). Work out the arguments (`$a0`-`$a3`, then `$t0`-`$t3`; floats in `$f12`...),
   the return value (`$v0`, `$f0`), the fields it reads (`lw $v0, 0x708($a0)` is a 32-bit field at offset 0x708), the calls it makes
   and the data it uses.
2. Write a C++ file with the declarations it needs and the function, named as in the disassembly. Use the shared types of `include/`
   when they exist, and of two wordings that both score 0 keep the typed one ([AGENTS.md](../AGENTS.md) "Preservation first").
   Data it refers to is an `extern` at retail's address; a function it calls is declared with the arguments it is given.
3. `python3 scripts/matching/try.py ADDRESS FILE.cpp` until it prints `score 0`. Read the diff: the lines that differ are the
   instructions to fix. Then check the usual fixes in [contributing/levers.md](contributing/levers.md).
   When the diff is a swapped register or an instruction order, do the compiler's arithmetic first (`regalloc.py`, then the priority formula and the
   source reconstructions in [contributing/matching.md](contributing/matching.md) "Reading the compiler's source") instead of trying more wordings.
4. Keep a near miss in `nonmatching/` with what still differs and move on.

## 4. Land

Only the lead lands code (workers never edit `src/`):

0. `claim.py verify WAVE` (a wave's lead): a fresh compile and `check_source.py` of every function's best logged run, one row each (`LAND`,
   `PARK` with the reason, `NEAR n`, `MISMATCH`). Worker reports are not the evidence; the log and this table are. `claim.py land WAVE` stages
   and adopts them, prints `will be parked` for a source that scores 0 but breaks a rule, and refuses when logged runs were made under another
   toolchain (an edit of the assembler, `config/us/sony_gcc29.txt` or `config/matching/symbol_addrs.txt` since the workers ran).
1. `python3 scripts/matching/record.py` registers the sources that score 0 (`--only 0xADDR ...`, or `make land ONLY="0xADDR ..."`, judges just
   those: the registry step takes seconds instead of minutes after a toolchain change; the byte gate that follows is the long part, about 12 minutes).
   Run one landing at a time: two at once rewrite `src/` under each other's build. A source that breaks a rule (`check_source.py`: inline asm,
   cleanup rules, padding local) is parked in `data/matching/asm-archive` or `cleanup-pending`, not matched.
2. `make src` publishes them to `src/`, then `make elf` must print `PASS`, and `make unit UNIT=<module>` must say every function links.
3. `make pal`, `make objdiff` and `make readme`, and commit `src/`, `config/eu/`, `progress/` and the README together
   (`make land` runs the whole chain). The commit body carries the new numbers and the commands that printed `PASS`.

A function that breaks the gate goes back to `nonmatching/`: a match is the full build, not a model's claim.
