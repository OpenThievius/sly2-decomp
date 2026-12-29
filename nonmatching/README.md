# Non-matching sources

Functions without a match, each with the **best source that compiles** with the original compiler (SN ProDG EE-GCC 2.95.3 build 1.36,
`-O2 -G0 -ffast-math -fno-exceptions`; the SDK range with Sony's ee-gcc 2.9). They do **not** produce the retail bytes. Since
2026-12-25 every counted function is matched: the drafts left here are all permanent blockers (`config/us/blockers.tsv`), which stay
assembly and are not attempted without a new finding (AGENTS.md).

- `nonmatching/<module>/<function>.<c|cpp>`: one function per file, grouped like `src/`. `.c` files are m2c drafts (with the
  mechanical fixes of `scripts/matching/export_nonmatching.py` candidates); `.cpp` files were written by hand and are the better
  starting point.
- `MANIFEST.tsv` lists address, name, size, file and `score`: the number of instructions that differ from the retail function (0 would
  be a match, and then the function belongs in `src/`).
- Nothing here is part of the rebuilt image. `make objdiff` compiles these files (`ninja nonmatching`) so objdiff can compare them
  with the retail code. A draft of a counted function shows as partial work in the *fuzzy* figure of the progress report; final blockers
  are left out of the report.
- Not covered by [the cleanup rules](../docs/contributing/code-cleanup.md): m2c drafts keep their `M2C_FIELD` accessors until someone
  finishes them.

To finish a draft of a function that is open again: edit it until `python3 scripts/matching/try.py <address> <file>` prints `score 0`, move it to your working copy
(`data/matching/src/fn/`), then `make land ONLY="0x<address>"`: it registers the match, publishes it (into its whole file when it
has one, `config/us/whole_files.tsv`), runs `make elf` and writes the reports; then `make unit UNIT=<module>`
([docs/matching/workflow.md](../docs/matching/workflow.md) "Land").

These files reconstruct code of Sly 2, which remains the property of its copyright holders (see
[THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md)).
