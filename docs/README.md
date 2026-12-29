# Docs

Folders: `build/` (setup, pipeline, progress, toolchain evidence, name recovery), `contributing/` (rules, matching, naming, checks), `matching/` (campaign procedure, levers, search tools),
`game/` (notes on the executable and its formats). Top level: the procedure and the port notes.

Start with [build/building.md](build/building.md) to build, or [build/name-recovery.md](build/name-recovery.md) to work on names.
Then [CONTRIBUTING.md](../CONTRIBUTING.md) and [AGENTS.md](../AGENTS.md).

Every counted US function and all data match; the state of the rest is in [README.md](../README.md) "Status". Open work: readable code,
what PAL does not yet reproduce, plainer forms for the `// steered:` matches. To read the code, start with
[game/code-map.md](game/code-map.md).

The pages in [matching/](matching/README.md) were written for the matching campaign. They are kept for steered matches and PAL differences.

| Page | Read it when |
| :--- | :--- |
| [game/code-map.md](game/code-map.md) | finding your way in `src/` and `include/` |
| [PORTING.md](PORTING.md) | what a native port needs from this repository, what the Sly 1 port teaches, platforms |
| [PRESERVATION_AND_PORT.md](PRESERVATION_AND_PORT.md) | why preservation comes first and what is added for a later port (shared types, the tie-break rule, blocker notes) |
| [suspected-original-bugs.md](suspected-original-bugs.md) | behaviour of the retail game that looks wrong and that the matched source reproduces |
| [workflow.md](matching/workflow.md) | matching a function from pick to land, for people and AI agents |
| [TOOLCHAIN.md](TOOLCHAIN.md) | which compiler, assembler and flags, in one table |
| [build/building.md](build/building.md) | setting up, `make elf` |
| [build/assembler.md](build/assembler.md) | a function is one instruction off and it is a `nop` (SN's assembler, the loop5 patch) |
| [build/compiler-identification.md](build/compiler-identification.md) | how the compilers were identified, and the SDK range's Sony compiler |
| [build/progress.md](build/progress.md) | regenerating the progress reports and what they count |
| [build/vu0-mmi.md](build/vu0-mmi.md) | why VU0, MMI and COP0 functions are permanent blockers, what was tried (measured 2026-11-04) |
| [build/inline-asm-helpers.md](build/inline-asm-helpers.md) | the shared inline helpers, and which blockers are compiled C (inline kind) |
| [build/name-recovery.md](build/name-recovery.md) | rebuilding the Ghidra projects and recovered names |
| [build/decompilation.md](build/decompilation.md) | the decompilation inputs and workflow |
| [contributing/matching.md](contributing/matching.md) | judging a function (what `score` counts), walls, the rulings, teams of workers |
| [levers.md](matching/levers.md) | fixing a near miss: the source changes measured to move the bytes, by round |
| [contributing/exceptions.md](contributing/exceptions.md) | what is allowed beyond plain C and why (`Sqrt`, flag lists, `steer-ok`, data in C) |
| [queue-worker.md](matching/queue-worker.md) | you are a worker claiming functions from a wave |
| [search-tools.md](matching/search-tools.md) | running the tools that search for a near miss's fix |
| [toolchain/](toolchain/README.md) | when a near miss is about scheduling, aliasing, loops, CSE, stack slots or allocation: how the compiler passes work, per pass |
| [ideas.md](matching/ideas.md) | things to try, derived from those notes, with how to measure each |
| [contributing/lessons.md](contributing/lessons.md) | before matching or touching the tools: what cost time before |
| [contributing/verifying.md](contributing/verifying.md) | checking a change without a full build: `make verify`, what it proves and what it does not |
| [contributing/code-cleanup.md](contributing/code-cleanup.md) | adding code to `src/` (the rules and warnings `make cleanup` applies) |
| [contributing/naming.md](contributing/naming.md) | naming a function, file, module or field |
| [contributing/function-status.md](contributing/function-status.md) | the registry of walls, levers and run history |
| [wall-hints.md](matching/wall-hints.md) | levers measured on register and scheduling ties (written while walls were open) |
| [build/recon-compiler.md](build/recon-compiler.md) | reading and dumping the compilers from their source reconstructions |
| [contributing/commit-messages.md](contributing/commit-messages.md) | writing a commit message |
| [game/executable-layout.md](game/executable-layout.md) | looking for where something sits in `SCUS_973.16` |
| [game/modules-and-units.md](game/modules-and-units.md) | what a module, a unit, a whole file and a data piece are |
| [game/vu1-microcode.md](game/vu1-microcode.md) | the VU1 microcode in `.vutext` |
| [game/sound-banks.md](game/sound-banks.md) | the sound system (989snd) and its bank format |
| [game/slymods-crosscheck.md](game/slymods-crosscheck.md) | cross-checking against the SlyMods wiki |
