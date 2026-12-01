# Fences, barriers and loop wrappers: what a placement search finds (2026-11-30)

**Status: pilot closed at two sources (Theo, 2026-11-30); see "Review" at the end.** The fence and the barrier are two shared helpers (`include/ps2inline.h`), last resort
only, each use tagged `// fence-ok:`; AGENTS.md has the rule. `do { } while (0)` outside a macro stays banned. The
numbers below come from scratch drafts.

## What was tried

Ratchet & Clank 3 ([rac3-uya-decomp](https://github.com/OpenRAC/rac3-uya-decomp), `docs/permuter.md`, "Empty asm passes") gets near misses
to 0 with three no-op edits that change the scheduler's and the allocator's choices without emitting an instruction:

| Edit | What gcc 2.95 does with it |
|---|---|
| register fence `__asm__("" : "+r"(x))` | `x` keeps its own pseudo; one more set and use in its life |
| read-only fence `__asm__("" : : "r"(x))` | one more use of `x` (a longer life, one more reference) |
| barrier `__asm__ __volatile__("")` | sched1 and sched2 move nothing across it; reorg won't fill a delay slot across it |
| `do { stmt } while (0)` around a statement | loop notes: references inside count one loop level deeper in the allocator's priority |

The search (`work/matching/scratch/fence/fence_beam.py`, not committed) takes a draft, generates every such edit at every statement, and
runs a beam search of up to six edits through `try.py`. It never reorders or removes a statement, so a variant means what the draft means.
(A mutation search that does reorder produced a wrong 19 for AllocZpr: `zpr->free[rest] = chunk` before the read of it.)

## Results

On 14 tie-class walls with a gap of 1 to 4 words (`config/matching/function_status.tsv`), at most 400 compiles each:

| Function | Before | After | The edit |
|---|---|---|---|
| func_001F2500 | 3 | **0** | `do { word.whole = 0; } while (0);` |
| RefOpMap | 4 | **0** | one `__asm__ __volatile__("");` before a call |
| the other 12 | 1 to 4 | unchanged | |

AllocZpr (0x170548, the tie that started this): 21 to 6 with one read-only fence on `head` (a fifth reference, as `regalloc.py` asks for), 23
to 2 with a wrapper, two barriers and a register fence. The last two words are a delay slot the entry fence blocks (retail has `addiu $s1,$v0,1`
in the slot of the entry `b`) and, with the wrapper, a `.p2align 3` that gcc adds before the label after it.

## What it says about the rules

- The wrapper form is already allowed in macro form (AGENTS.md: `do { } while (0)` "only as the form C macros take that the original plausibly
  had"); func_001F2500 would need a macro that plausibly existed, which is a judgement.
- The fence and barrier forms are banned. A ruling would have to name one shared helper per form in `include/ps2inline.h`, with no
  instruction emitted, measured on more than one function (the two above), and extend `tests/check_repository.py` and `record.scan`.
- `record.scan` did not see `__asm__ __volatile__ (` until c2a1dd07; a draft with a barrier printed `RULES: ok` before that.

Not tried: statement swaps with a dependency check, a temporary for an expression, the scheduler replay (`sched_explain.py`).

## Review (2026-11-30, pilot closed at two sources)

**Measured.** The placement search (`fence_beam.py`, scratch, gitignored; kinds F fence, B barrier, W wrapper, D, U) ran on 81 walled functions
(the tie class of `config/matching/function_status.tsv`), by gap in words:

| Gap | Searched | To 0 | Improved | Unchanged | Tool failure |
| :--- | ---: | ---: | ---: | ---: | ---: |
| 1-4 | 14 | 2 | 0 | 12 | 0 |
| 5-10 | 31 | 1 | 8 | 21 | 1 |
| 11-20 | 36 | 0 | 17 | 18 | 1 |
| total | 81 | 3 | 25 | 51 | 2 |

**Landed with a helper (2):** `RefOpMap` (552 B, one barrier) and `func_00241B18` (160 B, one barrier): 712 B, 0.057% of the code. The third zero,
`func_001F2500`, needs `do { } while (0)` outside a macro, which stays banned, so it is not landed.

**Near misses left:** `CMovieText_ClineWrap`, `PresetBentleyAccel`, `SetCmLookAt` at 2 words, `func_0020B140` at 3, `Swarm_AddSoCustomXps` 17 to 5,
`ClsgClipSoBspEdges` 16 to 6. `AllocZpr` (0x170548): best with the allowed helpers 10 (a read-only fence, kind U, reaches 6 but is not ruled; with the
banned wrapper 2); its wall row stays.

**Assessment.** The helpers paid on 2 of 81 (2.5%), small functions only. Past a gap of 10 words they move the score but never reach 0, so they do
not unlock the big walls. No function that got a helper had a plain wording found afterwards, and the helpers did not replace the wording search:
every candidate was already a walled near miss. The cost is small (two tagged lines, one README sentence, a checker rule).

**Recommendation (taken).** Close at two. Keep the helpers and both sources; `FENCE_PILOT_CAP = 2`, so a third use fails `make check` until a new ruling.
Reopen only for a finding that is not a longer search: a lever measured against a control that takes a class of walls to 0.
