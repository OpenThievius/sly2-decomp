# Fences, barriers and loop wrappers: what a placement search finds (2026-11-30)

**Status: a pilot (Theo, 2026-11-30).** The fence and the barrier may be used through two shared helpers (`include/ps2inline.h`), last resort
only, at most ten sources, each use tagged `// fence-ok:`; AGENTS.md has the rule. `do { } while (0)` outside a macro stays banned. The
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

On 14 tie-class walls with a gap of 1 to 4 words (`config/matching/walls.tsv`), at most 400 compiles each:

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
