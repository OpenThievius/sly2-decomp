# Third-party notices

sly2-decomp is GPL-3.0-or-later (`LICENSE`). It contains no game code or data. This file lists the projects whose work
it uses or was informed by, and under which terms. A license listed as "reference only" means we read the project to
check facts or learn how it is organised, and copied nothing from it.

## Reconstructed game code (`src/` and `nonmatching/`)

Most of this repository is GPL-3.0-or-later. The files under `src/` and `nonmatching/` are different: each reconstructs a function of
Sly 2: Band of Thieves (the files of `src/` match the retail executable byte for byte; those of `nonmatching/` compile but do not match yet), so the code remains the intellectual
property of its copyright holders (Sucker Punch Productions, Sony Interactive Entertainment). They are published for
interoperability and preservation research, as other matching decompilation projects do; the GPL covers our
tooling, not the game's own logic. The `.c` files started as output of [m2c](https://github.com/matt-kempster/m2c)
(GPL-3.0). No game data is included, and building or checking these files needs your own copy of the game.

**The maths library.** `__ieee754_sqrt`, `__ieee754_log10` and `__ieee754_pow` compute the well-known algorithms of
fdlibm, so their structure follows it. No fdlibm file is vendored or copied. fdlibm's notice: "Copyright (C) 1993 by Sun
Microsystems, Inc. All rights reserved. Developed at SunPro, a Sun Microsystems, Inc. business. Permission to use, copy,
modify, and distribute this software is freely granted, provided that this notice is preserved."

## Material included in this repository

**Names and notes from open licences.** AGENTS.md allows names, symbol maps, types, field offsets and notes from another project when
its licence permits it and it is listed here with its terms and what is used, before the material lands. Code from other projects is
not used. A project without a licence is read-only (facts and ideas, nothing copied). Attribution below stays as long as the material
does. Every borrowed name keeps its source visible in the data and is checked against retail.

| Project | License | What is used here |
| :--- | :--- | :--- |
| [TheOnlyZac/sly1](https://github.com/TheOnlyZac/sly1) (Sly 1 decompilation) | CC0 1.0 | Symbols, class tree and field offsets in `config/sly1/`; Sly 2 names derived from them in `config/recovered/`; the names of `DL`, `DLE` and `DLI` and their fields in `include/dl.h` of `XF`'s matrices `mat` and `matWorld` in `include/xf.h`, and of `CRef`, `TAG` and the `TAGK` kinds in `include/cref.h` (Sly 2's own tag values), of `SLOTHEAP` in `include/sw.h` (Sly 2's own size), and of the classes `PO`, `STEP`, `JT` and `STEPGUARD` in `include/po.h`, `include/step.h`, `include/jt.h` and `include/stepguard.h`, and of `CM`'s fields marked `source:sly1` in `include/cm.h` (layouts measured on Sly 2's own code). Names follow Sucker Punch's own. |
| [Campfirecrucifix/sly2-bevy-of-thieves](https://github.com/Campfirecrucifix/sly2-bevy-of-thieves) (Rust port) | MIT | Function and global names from its address comments, `config/recovered/bevy_*.tsv`. Copyright its authors. |
| [Joseph-DiGiovanni/ee-libs](https://github.com/Joseph-DiGiovanni/ee-libs) (open EE libraries, commit `9aee482`) | CC0 1.0 | Names of Sony SDK functions in `config/recovered/sdk_symbol_addrs.txt` (`source:ee-libs`): its libraries are built locally and compared with the executable. No code is copied. |
| SlyMods wiki (slymods.info) | CC BY-SA 4.0 | SEQ opcode names in `config/recovered/slymods_jsg_opcodes.tsv` and the notes in `docs/game/slymods-crosscheck.md`. These files stay under CC BY-SA 4.0; credit to the SlyMods wiki contributors. |

## Used as tools, not included

| Project | License | Use |
| :--- | :--- | :--- |
| [Ghidra](https://ghidra-sre.org/) | Apache-2.0 | Disassembly and decompilation, and its BSim feature for function similarity; `scripts/ghidra/` are scripts for it. |
| [Splat](https://github.com/ethteck/splat) (`splat64`) | MIT | Splits the executable into assembly and data (`make elf`). |
| [spimdisasm](https://github.com/Decompollaborate/spimdisasm) and [rabbitizer](https://github.com/Decompollaborate/rabbitizer) | MIT | The MIPS disassembler behind Splat; rabbitizer also decodes instructions in the compare tools. |
| [SN Systems ProDG for PS2 3.01](https://github.com/AngheloAlf/SN-Systems-ProDG_for_PS2_3.01) (a third-party mirror) | Proprietary (SN Systems / Sony) | `Ps2EeAs.exe`, SN's assembler, the one assembler of the build, downloaded by `setup.sh` (pinned commit and SHA-256) into the git-ignored `tools/ps2eeas/`, never committed or redistributed. |
| [ps2eeas](https://github.com/Joseph-DiGiovanni/ps2eeas) | MIT | An open-source C99 reimplementation of SN's `Ps2EeAs.exe`. `setup.sh` builds it at a pinned commit into the git-ignored `tools/`; the build uses it when present. Nothing from it is copied into the repository. |
| [decompals binutils for PS2](https://github.com/decompals/binutils-mips-ps2-decompals) | GPL-3.0 | The R5900 assembler, linker and objcopy (`setup.sh` downloads a pinned release). |
| [m2c](https://github.com/matt-kempster/m2c) | GPL-3.0 | First drafts of C from assembly (`include/m2c_macros.h`). |
| Python libraries (`requirements.txt`): [ninja_syntax](https://github.com/ninja-build/ninja) (Apache-2.0), [pyelftools](https://github.com/eliben/pyelftools) (public domain), [capstone](https://www.capstone-engine.org/) (BSD-3-Clause), [PyYAML](https://pyyaml.org/) (MIT), [fonttools](https://github.com/fonttools/fonttools) (MIT), [squarify](https://github.com/laserson/squarify) (Apache-2.0), [Pillow](https://python-pillow.org/) (MIT-CMU), [NumPy](https://numpy.org/) (BSD-3-Clause) | as listed | Build, name recovery and the progress site. Installed into `.venv`, not included. |
| [ghidra-emotionengine-reloaded](https://github.com/chaoticgd/ghidra-emotionengine-reloaded) | Apache-2.0 | R5900 (PS2 Emotion Engine) language support. |
| [decompals/wibo](https://github.com/decompals/wibo) | MIT | Runs the Windows compilers on macOS in the matching scripts. |
| [decompme/compilers](https://github.com/decompme/compilers) | per compiler | Source of the SN ProDG and other PS2 compilers used for matching tests. Proprietary compiler binaries are not redistributed. |
| [objdiff](https://github.com/encounter/objdiff) | Apache-2.0 | Compares the rebuilt functions with the retail assembly and writes the progress report (`make objdiff`). |
| [clang / LLVM](https://llvm.org/) | Apache-2.0 with LLVM exceptions | Syntax checks of generated C++ and headers. |

## Reference only (nothing copied)

| Project | License | Why we read it |
| :--- | :--- | :--- |
| ProjectCane (Sly 1 PC port, theclub654) | No license, all rights reserved | How a PC port of this engine handles rendering, input and files. No code, layouts or names from it are published here. |
| [lombyte-project/Lombyte](https://github.com/lombyte-project/Lombyte) (Ratchet & Clank decompilation) | GPL-3.0 | Repository layout, dotfiles and contribution docs. Structure only. |
| [decomp.wtf](https://decomp.wtf/) | not stated | The compile-and-diff workflow of `scripts/matching/try.py` follows its design; no code was taken. |
| [OpenRAC/rac1-decomp](https://github.com/OpenRAC/rac1-decomp) (Ratchet & Clank 1 decompilation) | GPL-3.0 | What SN's assembler does that GNU `as` does not, and a list of compiler levers (`docs/build/assembler.md`, `docs/contributing/levers.md`). Read for its findings; nothing was copied. |
| [OpenThievius/sly1-decomp](https://github.com/OpenThievius/sly1-decomp) (Sly 1 PS2 decompilation) | AGPL-3.0-or-later | Same maintainers as this project. Since 2026-11-14 its names, types, field offsets and C may be used as drafts for Sly 2 functions (AGENTS.md "Rules"): a draft must still score 0 and pass `make elf`, and code kept from it stays under its AGPL-3.0 notice, with `source:sly1-decomp` in the commit body. Before that date only its `docs/AGENT_WORKFLOW.md` list of compiler levers was read as ideas (each re-measured here first) and its worker tiers followed. Local checkout in `work/sly1-decomp`, never committed. 2026-11-27: the idea of its `tools/volatile_slots.py` (put a volatile store into the delay slot of the jump after it) was read and re-measured; `scripts/build/delay_slots.py` is written here from the retail words and shares no code. 2026-11-28: the ideas of its `tools/tsearch.py` (a beam search over rewrites of a near miss) and `tools/sitesearch.py` (statements written in at one site) and the reasons its toolchain notes give for each rewrite were read; `scripts/matching/source_tree.py`, `meaning_rewrites.py`, `tsearch.py` and `sitesearch.py` are written here, re-measured on our near misses, and share no code or text with them. |
| [morluto/rea](https://github.com/morluto/rea) | MIT | Evaluated as a reverse-engineering tool, not adopted. |

## The game

Sly 2: Band of Thieves and the PS2 SDK are copyrighted by their owners (Sucker Punch Productions, Sony Interactive
Entertainment). Names, addresses and types here describe the game for interoperability. No executable, disc image,
disassembly or decompiler output is included: you supply your own legitimate copy (`setup.sh`).
