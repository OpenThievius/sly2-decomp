# Verifying a change

`make verify` answers one question about the working tree: does every compiled unit, US and PAL, still produce the object it produced
at the baseline (HEAD, or `BASE=<commit>`)? The baseline must have passed `make elf` and `make pal`; an object with the same sections
and relocations then links to the same bytes. It runs no link and no split.

```sh
make verify-prime          # after make elf and make pal: compile the baseline, record what git does not track (about 2 min)
make verify                # per change
make verify BASE=main      # a whole branch
.venv/bin/python scripts/verify_change.py --current <commit> --base <commit>^
```

## What it does

1. Drops the changed files whose tokens are the same (comments and spacing); asm with operands and statements that use `__LINE__`
   keep their lines, and a file with a literal over several lines is compared as text.
2. Takes the units whose include closure or compile options changed.
3. Runs retail's `cpp.exe` on both sides: equal output needs no compile.
4. Compiles the rest with retail's compiler and `ps2eeas`, and compares sections, relocations and the place of every symbol an
   object defines. PAL only where `VERSION_EU` is read.
5. A renamed symbol must be defined by a unit or a symbol list (`symbol_addrs`, `host_aliases.tsv`, `suffixed_globals.tsv`) at the
   same address. A name that was already undefined and is only renamed is not counted.
6. Checks that no affected file stops compiling on a host, and applies the cleanup rules to the added lines.
7. Compares what git does not track with what `make verify-prime` recorded: the lab copies `make pal` compiles (`data/matching`),
   the compilers, the assembler, the default flags and an untracked dependency file. Any difference fails: run `make elf` or
   `make pal` on it, then `make verify-prime`. Priming states that the current lab copies and tools passed those.

Exit 0 means all of it was proved. Anything else is listed, including what it cannot judge: a change to the build tooling (the
`Makefile` and the dependency files included) or a linker input, and a new or removed unit. Run `make elf` (and `make pal`) for those.

## How long it takes

Measured on a 10-core Apple Silicon Mac that was also running other work:

| Change | Time |
| :--- | ---: |
| comments only | 1 to 2 s |
| one source | 3 to 5 s |
| a header 475 units include | 10 to 35 s |
| a commit that reaches 400 to 1,300 units | 25 to 50 s |
| a declaration in `types.h` (4,334 units) | 130 to 210 s |

Edit widely included headers in batches and verify them in the background.

## What it does not prove

- The link, the data tables' placement and the reports: `make elf`, `make objdiff`, `make pal`.
- The lab copies under `data/matching` are not compiled: it only refuses when they differ from what was primed, and with
  `--current` (a commit) it does not look at them.
- Whole files with `INCLUDE_ASM` are assembled from the existing `build/splat`.
