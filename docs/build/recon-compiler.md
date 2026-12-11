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
