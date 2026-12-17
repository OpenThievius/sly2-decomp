# Source reconstructions of the compilers (local tools)

2026-12-11. Three compilers have public source reconstructions that rebuild on i386 GNU/Linux. We build them in Docker into `work/ref/out/`
(`scripts/build/build_recon_compilers.sh`; never committed, `work/` is ignored) to **read and instrument** what the compiler does. Retail's own
compilers stay the judge: a match is still retail's `cc1plus.exe` / `cc1` / `as.exe` reproducing the bytes ([matching rules](../contributing/matching.md)).

| Name | Source (pinned) | Output |
| :--- | :--- | :--- |
| `sn136` | [Joseph-DiGiovanni/gcc-2.95.3-sn](https://github.com/Joseph-DiGiovanni/gcc-2.95.3-sn), branch `sn-ps2-1.36`, `d01b4cc0` | `cc1`, `cc1plus`, `cpp` (SN 2.95.3 BUILD 1.36) |
| `sony991111b` | [Joseph-DiGiovanni/ee-gcc-2.9-sony](https://github.com/Joseph-DiGiovanni/ee-gcc-2.9-sony), branch `ee-991111b`, `07339172` | `cc1`, `cc1plus`, `cpp`, `as-new` |
| `sony991111-01` | same repository, branch `ee-991111-01`, `375b36f2` | `cc1`, `cc1plus`, `cpp`, `as-new` |

Both repositories are GPL (the SN branch and the 991111b branch are GPL-3 as a whole because they build on the Lombyte patches). The SN tree is a
reconstruction of SN's closed source from its public GameCube release and SN's binaries, so it is a hypothesis that the measurements below test.

## Ruling (Theo, 2026-12-11)

Reading these sources is allowed, and building them as local tools. They are public GPL source (Sony's own GPL release of its EE compiler, SN's GPL
GameCube release and a public reconstruction on top), not SDK source, samples or headers, and not leaked or NDA material. Nothing from them goes into `src/`, and
the repository never holds the trees, their build output or a compiler binary (`work/` is ignored). A name, lever or explanation that came from reading them
says so in the commit body or note (`source:recon-compiler <file>`), and a lever is accepted only once retail's compiler scores it. AGENTS.md "Derive the code ourselves"
has not been reworded for this; the maintainer decides whether it should be.

## Validation (2026-12-11)

Same input to the retail program and to the reconstruction, assembly compared line by line (the `.file` line of the Sony driver's temporary name ignored):

| Compiler | Input | Identical |
| :--- | :--- | :--- |
| SN 1.36 `cc1plus` vs retail `cc1plus.exe` | 60 + 599 matched `src/` units, 277 `nonmatching/` drafts, 80 `src/` units with `-fmove-all-movables` | 1,016 of 1,016 |
| Sony 991111b `cc1`/`cc1plus` vs `ee-gcc2.9-991111b` | 410 sources of `src/sdk` (`-O2 -G0`) | 410 of 410 |
| Sony 991111b `as-new` vs `as.exe` | 150 of those outputs (`-G0 -O2 -mabi=eabi`) | 150 of 150 objects |
| Sony 991111-01 `cc1`/`cc1plus` vs the prebuilt `ee-gcc2.9-991111-01` | same 410 sources | 410 of 410 |
| Sony 991111-01 `as-new` vs its prebuilt `as` | same 150 outputs | 150 of 150 objects |

Not tested: C input to the SN `cc1`, flag sets other than the build's own, the SN preprocessor (the reconstruction's `cpp` is "v2.05", our 1.36
toolchain ships `cpp.exe` v2.12: the runner keeps retail's `cpp.exe`), and the PAL-only flags.

## Using it

`EE_SN_RECON=work/ref/out/sn136 python3 scripts/build/compile_unit.py ...` (the `compile_assembly` path of `scripts/build/compile_unit.py`, which `regalloc.py` uses
for dumps): preprocess with retail's `cpp.exe` under wibo, compile with the reconstructed `cc1plus` in Docker (`linux_runner`), RTL dumps (`-dl -dg -dS ...`) land
beside the output. It is **2x slower than wibo on an Apple Silicon Mac** (100 compiles: 17.6 s against 9 s, the i386 container is emulated), so it is opt-in and
never the default. A native Linux host would not pay that. The reconstruction does not build natively on macOS arm64 (the host config needs i386 SSE2, 32-bit `long`
and pointers: `x-sn` passes `-msse2`).

A lever found by reading or running the reconstruction counts only after it scores 0 on retail's compiler (`try.py`), like any other.

## Consolidated repositories (2026-12-17)

Joseph-DiGiovanni published two consolidated repositories (GPL-2.0, forks of gnutools/gcc and gnutools/binutils-gdb) that supersede the three pins above. They are
read and built locally under `work/ref/digiovanni/` and `work/ref/out-new/`, never committed, and `scripts/build/build_recon_compilers.sh` still builds the old pins.

| Name | Source | Commit | Built |
| :--- | :--- | :--- | :--- |
| `sn136` | [ee-gcc](https://github.com/Joseph-DiGiovanni/ee-gcc), branch `sn-2.95.3-1.36` | `0804bfc8` | `cc1`, `cc1plus`, `cpp` (the recipe of `build_sn136`, `contrib/gcc_update --touch`) |
| `ps2eeas`, `ps2eeas5` | [ee-binutils](https://github.com/Joseph-DiGiovanni/ee-binutils), branch `ps2eeas`, `--enable-win32-compat`, `--with-short-loop=6` and `5` | `a8c01a9d` | `gas/as-new` |
| `as01`, `as01noswap` | same repository, branches `ee-991111-01` and `ee-991111-01-noswap` | `76a39882`, `c388643b` | `gas/as-new` |

Not built: `ee-gcc` branches `ee-991111b` (`cdb4f8db`), `ee-991111-01` (`31ec83a4`) and `sn-2.95.3-1.14` (`2ad1cc22`, new here), and the `ee-991111b` assembler.

| Compared | Input | Identical |
| :--- | :--- | :--- |
| new `sn136` `cc1plus` against retail `cc1plus.exe` | 400 sampled `src/` units (seed 7) | 399 of 400 with the float comments (`e+38` against `e+038`) and the random temporary name in `_GLOBAL_$I$` symbols masked; the one left is such a name that the mask missed (`SaveSprBuf_file.cpp`), which the old reconstruction shows too |
| the same, 80 units | also the old reconstruction | old 79 of 80, new 77 of 80 (two units differ in the float comment `e+38` against retail's `e+038`: without `--enable-win32-compat` the host's number formatting shows; assembly otherwise identical) |
| `ps2eeas` source builds against the pinned binaries | 4,385 non-SDK `src/` units, 141 of them with a loop the padding changes | 4,385 of 4,385 at `N=6` and at `N=5` (docs/build/assembler.md "A source build of `ps2eeas`") |
| Sony `as01noswap` against `as.exe` | 416 `src/sdk` units | 416 of 416 |
| Sony `as01` against `delay_slots.py` + `as.exe` | the same | 413 of 416: it also fills delay slots retail leaves empty (docs/build/assembler.md "Delay slots of the SDK range") |

The new `sn136` tree differs from the old pin in about 294 source files under `gcc/` (`config/mips/mips.c` by 2,152 lines) yet behaves the same on these samples; the
old validation covered 1,016 units, this one 400. The `ps2eeas` branch is a reconstruction of closed SN code; AGENTS.md's 2026-12-11 ruling names the compilers, and
Theo asked on 2026-12-17 for this one to be read and built locally; a row in docs/contributing/exceptions.md is still open. Retail's tools stay the judge.
