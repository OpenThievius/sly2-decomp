# Function status: walls, blockers and run history

One place answers "should anyone try this function?": `python3 scripts/matching/status.py show 0xADDRESS`. Queue tools (`claim.py init`, the
searches) ask the same module (`scripts/matching/status.py`), so a rule lives once.

## Where a reason can come from

| Source | Kept | Holds |
| :--- | :--- | :--- |
| `config/matching/function_status.tsv` | committed | one row per function someone measured or read: `kind`, `class`, `reason`, `evidence`, `unlock`, `reviewed`, and for hard rows one line of `semantics` (and `fpu`) |
| `config/us/blockers.tsv` | committed, derived (`make blockers`) | the permanent blockers found from the instructions: VU0, MMI, system, remnant. Never copied into function_status.tsv (`make check` fails on a duplicate) |
| `data/matching/history.tsv` | local | one row per function distilled from every run: tries, arms, the lowest score ever logged (information only), the registry best last seen and the tries since it improved, runs that scored 0 |
| `data/matching/notes/<ADDRESS>.md` | local | free-form notes; `claim.py init` prints the path of one before queueing |

`kind` in function_status.tsv:

- `hard`: never C (a `$gp` access, hand-written code, a fragment). Stays original assembly.
- `helper`: needs a shared helper of `include/ps2inline.h` or `include/vu0inline.h` that does not exist yet. Adding one unlocks it.
- `soft`: a measured give-up (`class` `tie` for a register or scheduling tie, `toolchain` for a compiler or assembler limit). `unlock` says what would justify a retry.

An open function is `exhausted` when its history shows at least 100 runs over 3 arms and 75 runs since its last progress. Progress is a new lowest score under the same toolchain fingerprint, the first run under a new one (the registry best is rejudged after a toolchain change), a run below the registry's best (`data/matching/functions.tsv`), or that best getting lower (`try.py --record`, a landing). The flag latches: a toolchain change restarts the count but does not lift a wall (a measured lever does), and only a lower registry best, or a run below it, clears it. Re-judging a draft is not progress, and the lowest score in the log (`best` in history.tsv) can come from an old toolchain, a wrong-call draft or a banned construct, so it never decides. The thresholds are measured, not guessed: `history.py replay --sweep` runs the rule over the archived history of every matched function, and at 100 / 3 / 75 it would have blocked 2 of 5,830 before their first 0, against 227 to 277 at the first guess of 20 / 3 / 15, while flagging 75 open functions (97% of what it flags never matched). Changing them means `rebuild`. That is computed when asked and never
stored: it measures effort, not proof (`UpdateAsegaIeaCur` matched after 289 runs once a structural change was found), so the way past it is a
named finding, as for any other wall.

**2026-12-23 (maintainer): every wall was lifted for a re-attempt.** The `soft` and `helper` rows moved to
`config/matching/function_status_archive.tsv`: their reasons are old hypotheses, not facts (an audit of 12 found most wrong). No tool
reads that file. A function that fails again gets a new row here.

## Levers: how a soft wall expires

`config/matching/levers.tsv` lists findings that may unlock soft rows: `id`, `date`, `applies_to` (classes), `finding`, `evidence`, `measured`.
A lever counts only when `measured` is `yes`: a lever measured against a control that took another function of its class to 0, or a toolchain
change measured on two functions (AGENTS.md). One function's improvement is a lead, recorded with `measured` `no`.

A soft row is *due* for a measured lever of its class that is newer than its `reviewed` date (no date: every measured lever of its class). `status.py due`
lists them; `claim.py init --unlock lever:<id>` queues exactly those, and nothing exhausted. Any other `--unlock '<finding>'` lets every blocked
function through, as before, and the finding goes in the commit.

## Working on it

- Before a wave: `claim.py init` prints what it skipped and why; read `note` lines. To look at one function: `status.py show`.
- A function ends NEAR after its bound: add a `soft` row (`class`, `reason`, `evidence`, `unlock`, today's date as `reviewed`). A blocker that
  needs a helper gets `helper`; one that stays assembly gets `hard` and its line of semantics, noting PS2 FPU behaviour where results depend on it.
- A function is retried and fails: update its `reviewed` date, so a later lever is measured against that attempt.
- A function matches: delete its row (`make status-check` finds the rows of matched functions where the local registry exists).
- `make check` runs `status.py check` on the committed files: columns, kinds, an `unlock` on every soft row, no duplicate of blockers.tsv, lever fields.

## Run history

`work/matching/runs.log` is one line per `try.py` run, appended by `try.py`, `tsearch.py` and `sitesearch.py`. It reached a million lines (127 MB,
844 MB of kept sources), mostly one source judged again and again, so it is distilled:

```
.venv/bin/python scripts/matching/history.py update     # fold new lines into history.tsv (incremental: history.meta holds the offset)
.venv/bin/python scripts/matching/history.py compact    # update, gzip the log to work/matching/archive/, keep the lines something reads

.venv/bin/python scripts/matching/history.py show 0x1B6CC0
.venv/bin/python scripts/matching/history.py rebuild work/matching/archive/runs-<stamp>.log.gz   # redo history.tsv from a full archived log
.venv/bin/python scripts/matching/history.py replay --sweep    # the exhaustion rule over the matched functions' history: its false positives
```

`compact` keeps every line of a wave under the current toolchain fingerprint (what `claim.py status`, `verify` and `land` read), each new best score,
the first source that scored 0, and the last line of each (arm, function) under the current fingerprint; then it prunes the kept sources nothing
names. Run it between waves, never while workers run (a live arm's `TRY_BUDGET` counts its lines). A score of 0 in the log is not a match: `make elf`
decides. The first compaction (2026-12-01) took the log from 1,014,391 lines to about 10,000 and `kept/` from 844 MB to 44 MB.

## One row per function: the registry

`config/matching/function_registry.tsv` merges every per-function table (`src/MANIFEST.tsv`, `nonmatching/MANIFEST.tsv`,
`config/us/blockers.tsv`, `config/us/inline_functions.tsv`, `function_status.tsv`, `config/eu/c_status.tsv`) into one row per function
with a derived `state`: `matched`, `blocker` (a `blockers.tsv` row or a `hard` row here), `wall` (a `soft` row), `draft` or `asm`.
It is generated, never edited: `python3 scripts/function_registry.py --write`. `make registry-check` (part of `make check`) fails when
two tables contradict each other (a function both matched and a draft, a row for a file that is not on disk, two names or sizes) or when
the view is stale. On a machine with `data/matching/functions.tsv` and `history.tsv` it also prints their disagreements as warnings.
