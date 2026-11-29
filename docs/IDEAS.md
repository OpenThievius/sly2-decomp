# Ideas to try

Things to try that come from the Sly 1 decomp's compiler notes and our own findings, written for our near misses. Each is a hypothesis, not a
result: measure it (`scripts/matching/try.py`, `classify_diffs.py`, `regalloc.py`, `sched1.py`, `globalalloc.py`), then tick it, strike it, or
move what you learned into [contributing/lessons.md](contributing/lessons.md). Mechanisms are in [toolchain/](toolchain/README.md); rules that limit
a lever are in [AGENTS.md](../AGENTS.md). Format: `- [ ] **Title**: what to try; which near miss it fits; how to measure`. Add the date and the
result when you close one. A zero from a search tool is a lead, not a match: read the diff (a search once kept a `commute` edit that changed the
polynomial's meaning).

## 0. Tools and pairing (from the first pass, 2026-11-14)

- [x] **Port `tsearch.py` and `sitesearch.py`** from `work/sly1-decomp/tools/`: first diff their rewrite library against `rules.py`, `neighborhood.py` and
  `mutate.py` (list what is new: named-constant, repeat-expression, param-order, callee-return, reuse-variable, test-in-each-arm, case-order,
  chained-assignment, struct-store), port only those; `sitesearch.py` inserts candidate statements at one site and is new to us. Measure on the 106
  near misses of score 5-16: how many each finds that `neighborhood.py` did not. **Result (2026-11-28):** `scripts/matching/tsearch.py`, `sitesearch.py`,
  `meaning_rewrites.py` (18 rewrites) and `source_tree.py`, new code (docs/contributing/search-tools.md has the inventory, what was left out and the pilot). Only 4
  unwalled game-range near misses score 5-16, so the pilot took all 26 unwalled ones up to 100 plus the 24 game-range tie walls of score 8 or less: at 300 candidates
  each, tsearch/sitesearch beat neighborhood.py on 6 functions (StoreAudioModeInSave 9 to 0 by a `const` pointer local, not landed yet), neighborhood.py won more words
  (93 against 67) but six of its 14 wins changed the meaning; no tool moved a tie wall.
- [ ] **Pair Sly 2 with Sly 1 names, types and layouts by script, no agents.** Their `config/us/` (`classes.tsv`, `members.tsv`, `methods.tsv`,
  `dispatch.tsv`, `tables.tsv`, `installers.tsv`) and `include/*.h` (~574 headers, `names.h`) against our `config/recovered/` and `include/`: pair by
  class descriptor and method-table shape, then check every field offset against Sly 2's own code before it lands (Sly 2 regroups classes and moves
  fields). Source tag `source:sly1-decomp`; AGENTS.md "Rules" allows it as a draft.
- [x] **Sly 1 bodies as automated seeds.** For each Sly 2 function paired to a Sly 1 body (`exact`/`bsim`, never under ~90 bytes): compile the **Result (2026-11-14):** `sly1_seed_extract.py` and `sly1_seed_run.py`. 195 unmatched Sly 2 functions have a Sly 1 body; 172 compile and score. 9 score 0, 6 at 1-4, 9 at 5-16, 50 at 17-64; the draft beats our best on 69 (56 by 10 or more). Controls (777 matched): 223 at 0, 119 at 1-4, 161 at 5-16. Eight of the nine zeros landed (CroutDecomp, ResetGs, VBlankS_Interrupt, BlendDisplayOnBufferMismatch, the VU_FLOAT constructor, three soft-float `.c`): the work per function is to keep the Sly 1 body, give it our `types.h`, and rename its callees and globals to the addresses `try.py`'s LINK lines print. `PosSmooth` (0x11F088) is the ninth: its Sly 1 body uses a `Vu0::Vec` API (Sub, Length, MulX, MulAddX, Scalar) our headers lack, so it waits for the helper rulings (multi-instruction helpers). The other 15 seeds within 16 words: `sly1_seed_flatten.py` makes standalone sources; 5 compile in our pipeline (ChooseEmitVelocity 14, CplsgFindEdgePath 15, func_0023D338 4, sinf 10, func_0024FAD0 3) and `neighborhood.py` (800 compiles each, link check off with `SCORER_NO_LINK=1`) found nothing lower; the other 10 need their Sly 1 per-file flags in the scorer first. Next: the 24 at most 16 words, then feed the 17-64 ones to `neighborhood.py`.
  Sly 1 C as a draft, score it, feed anything within 64 words to `neighborhood.py`. Measure the hit rate on the 300 near misses of score 17-64
  before spending any agent tokens (the 2026-10-23 pilot cost 270k tokens per fix through agent review).
- [ ] **Make the neighbourhood search keep meaning.** (2026-11-28: `tsearch.py` keeps meaning by construction and prints every step as a diff; the pilot found six
  meaning-changing neighbourhood wins of 14, listed in search-tools.md. `mutate.py`'s commute, flip_comparison, toggle_cast and swap_adjacent are still unchecked.) `neighborhood.py` and `mutate.py` rewrote an asinf polynomial (`commute`) and moved a store past its
  use in fmodf (`swap_adjacent`) and still scored better: add a cheap equivalence check (compare the dumps' RTL after cse for the same inputs, or
  refuse reorderings across a read of the same variable) or at least print each winning edit for review.
- [ ] **Ask for rulings** (listed in [toolchain/vu0-mmi-and-builds.md](toolchain/vu0-mmi-and-builds.md) section 3): register-variable `"j"` inputs for
  fixed-register `vcallms` interfaces; multi-instruction non-volatile helpers with an output; a volatile `mfc0` helper.
- [ ] **Open libm and fmodf.** `__ieee754_fmodf` is at 1 word (`bnez` against `bgtz` in the loop test; `while (n--)` and `n-- != 0` give a top-tested
  loop, `n-- > 0` the right shape): read the loop dump (`-dL`) for why the first two convert; `__ieee754_powf` (0x248038, 2,176 bytes) has no draft.
  Both are listed in `config/us/sony_gcc29_01.txt`. Re-test the five libm sources that landed after any toolchain change.
- [x] **Registry sizes of split-cut functions.** A function whose switch bodies sit behind a second `jr $ra` is registered at the first piece's size, so
  `try.py` compares only that piece and the score stays high for a source that is right. **Result (2026-11-15):** `boundaries.py find` listed exactly three
  groups not yet in `config/matching/merges.tsv` (GetBentleyMode, func_0018D620, GetMurrayMode, 120 bytes each, 0x48 before the next symbol); after
  `find --write` and `apply` their existing `nonmatching/` sources scored 0 and landed. Every function the tool lists is in the merges file now.
  The other registry/manifest size gaps over 8 bytes (memmove, `__ieee754_log`, CploFindSwObjectsByClass, GetXfLocalRateMatrix) cross no branch: not this wall.
  Run `boundaries.py find` after any re-split, before judging a near miss with a high score on a switch.
- [x] **Local-model drafts (2026-11-14, 342 near misses of 400 bytes or less, 124 judged).** A candidate scored with `try.py` after splicing it into its
  `nonmatching/` source beat our score on 21; 16 of those passed `check_source.py`, and 8 of the 16 were permanent blockers (7 VU0, 1 gp) whose body the model
  had dropped. The three jump-table ones were the size wall above (the model's score was against 12 of 30 words). One Sonnet worker per remaining
  function found one real match (func_001C4228: the addresses of two by-value parameters go into a pointer array, no padded locals struct). Judge any
  candidate by splicing and `try.py`, never by the tool's similarity; filter `config/us/blockers.tsv` before sending workers (the first bulk run of 252
  functions spent half its time on blockers). Second look at 252 results (2026-11-15): 95 scored, 8 below our draft, none at 0, and a lower score can be a
  draft that dropped code: func_00259AC8's model draft is 5 instructions against 12 (score 9; the faithful 9-instruction draft with a `volatile` register field
  scores 11), func_0023AA68's is 8 of 23, FilterColorRgba5551's 31 of 52, func_00236918's 12 of 18. Compare the "target N instr, ours M instr" of `try.py`
  before adopting; `adopt.py` only compares scores. The one real gain was func_0013FAD0 (the worker's 5, 25 of 27 instructions).
  Final (run finished, 282 results, about 6 hours of model time): 128 blockers, 118 scored, 28 did not compile once spliced, 16 below our draft, none at 0; of the
  16 only func_0013FAD0 was complete and rule-clean (the other 15 had 35 to 90 percent of retail's instructions, or kept M2C macros: UpdateVjoyStick 86 to 69
  has 87 of 77 instructions but is rejected by the cleanup rules). Verdict: the model finds no matches on near misses of 400 bytes or less that the repo's own
  searches missed; the useful products of the trial were the size wall, the stack-frame pattern and the missing-symbol scan, found while reading its results.
- [x] **Empty frame, the unused `VECTOR local`.** **Result (2026-11-15):** retail has 9 leaf functions whose whole frame is `addiu $sp,-0x10` in the first
  delay slot and `+0x10` at the return, with no stack access; 5 were matched with an unused `VECTOR local;` (PasegaFindAseg, PsmaFindSm, PcmdFindScriptLabel;
  PshdframesFromOid and PsaaFromOid get it another way). The four open ones (FBlotObscured, PasegaFindAlo, PsmaFindAlo, PseqnodeFind) matched with the same
  local, a plain name and a real type; `check_source.py` only flags the names scratch, junk, dummy, unused and spill. No other leaf frame in retail has an
  unused top; the two left are libgcc (`__udivdi3`, `__umoddi3`).
- [ ] **Frames 0x10 short.** `frame_diff.py` on the open game functions with an unused 16-byte block shows three whose frame is exactly 0x10 smaller than
  retail's: UpdateSoRoot (0x50 against 0x60), WarpJtToSafePoint (0x90 against 0xA0), Swarm_Update (0xB0 against 0xC0). **Result (2026-11-15):** the cause is
  not always a missing local. UpdateSoRoot: yes, `VECTOR local;` makes the frame identical, and it matched (landed 1e9e8ef7) once `plo = pso` moved right after
  the `cgeom` check and `LO::Slot13` took `(int, SO*)` in lo.h (retail calls slot 13 with two arguments). WarpJtToSafePoint: no, retail saves six s-registers
  where ours saved five, and the frame follows from that; a worker took it from 48 to 6 (write `pjt + 0x2C0` at each use, no shared local, which keeps the
  pointer in two registers; declare `B_003DD490` as a struct with `s32 fade` at 0x3E60). The last 6 words were the vtable pointer going to `$v1` and the first
  callee to `$v0` in retail: slot 30 (0xF0/0xF4) in lo.h had no argument although the call passes `pjt+0x1B0`; with `Slot30(void *)` and slots 29 and 30 as
  real virtual calls on a `JT *`, the score went 6 to 1, and the missing `D_FLT_002BF940` symbol took it to 0 (landed cc7f25b4, every other Slot30 user re-proved). Swarm_Update is a `.c` draft with
  no `VECTOR`: needs the C++ rewrite first. SolveDzg and SolveDzgPrefilled have frames far larger than retail's (0x480 against 0x70): a different cause.
  Unused blocks are common in matched functions with calls (244 matched, 28 open: outgoing argument space), so only a frame-size difference counts.
  Check the saved-register count before adding a local.
- [x] **Score-0 rows in `nonmatching/MANIFEST.tsv` (2026-11-15).** 13 rows scored 0, but only 3 were unlanded sources (whole-file merges, found by
  `make src`'s "not published" lines). The other 10 are already `matched` in `src/MANIFEST.tsv`; the image build just cannot use their C objects
  (`gen_progress_report.py` calls a function `c` only when `config/us/swapped.tsv` has it, else `matched`). A debug copy of `link_image.py` that printed each
  `continue` gave: GoalNotice_SetState, SetDprizeDprizes and func_002425F0 fail `retarget_rodata` (their rodata cannot be placed: the same family as the
  StartNextSeqnodeRecord blocker); func_001110D8 and func_00112100 (96 bytes) have an object larger than their span or none; func_0021BBD0, func_0021C0D8,
  func_0021C5F8 and InitFragile are whole-file members; snd_GotReturns is a candidate but is the one function that differs when linked (`link_image.py
  --fresh`: 1 differ). `make_whole_files.py --land 0x155D90` landed func_00155D90 (1f7bca39). The other two whole-file landings fail on a callee declared two
  ways. GetSeqnodeObjectPosRad passed `VECTOR *` where AddJsgContext_file.cpp declared `FindCrvClosestPointAll(void *, QW, int, int, int, float *, float *)`:
  the callee's own code uses a3 and t0 as 128-bit store targets (`sq`, `sqc2`), t1 and t2 as float stores and a2 as a forwarded pointer, so the file now
  declares `(void *, QW, void *, void *, void *, float *, float *)` and it landed (43420098). func_00200F58 landed too (bd7b32a8), in three steps. (1) Its draft
  declared `__as__4CRefRC4CRef(RefT *, RefT *)`, which GCC 2.95 reads as an operator= in the merged file: a `CRef` with `operator=` and `*dst = element`
  (as the sibling RefSetArgListFromPvs does) scores the same 0. (2) The merge drops a declaration only when it is textually identical to the file's, and
  reports a conflict otherwise, so each callee both sides declare needs one shared declaration: `void *` for PairHandle_Init, PairHandle_Assign, CRef_Destruct,
  CRef_ConstructPair, RefGetPeopid and FreeSlotheapPv, `char B_004520A8`, and the file's EOPID gained `ibGet` and `fieldC` (still 0x28 bytes).
  (3) Reproduce a merge failure with `make_whole_files.insert_function(whole_text, address, source, False, "c++")`, write the text out and `try.py` it
  with `--quiet`: the compiler then lists every conflict, where the dry run reports only the first. Also open: the five unplaceable objects and snd_GotReturns.
- [x] **Link hunks and missing symbols (2026-11-15).** `classify_diffs.py` on the 462 unmatched functions: 95 have a `link` hunk and none has only link hunks, so no
  score of 1 was hiding there. But a link hunk can sit behind another one: WarpJtToSafePoint (link+register, 6) needed both a real virtual call on slot 30 and
  the missing float symbol `D_FLT_002BF940`, and matched (cc7f25b4). The kept diffs name 205 symbols as `unknown` (the link check's `LINK: X = unknown, binary
  0x...`): 62 are address-named (`D_FLT`, `B_FLT`, `RO_FLT`, `RO_STR`) with the name's address equal to the binary's, and went into `symbol_addrs.txt` as
  `source:provisional` (d6cb6f7b): 30 of the 36 functions that use them scored 1 or 2 lower, none reached 0. 17 more disagree (the name's address is not the
  binary's, e.g. `D_FLT_002BF438` against 0x2bf434): a wrong global in the source, not a missing entry; `.rodata` ones are function-local. Read the LINK
  lines of any near miss before reading its register hunks.
- [x] **The six "wrong global" functions (2026-11-15, three Sonnet and three Opus workers, none reached 0).** The hint was wrong for most: the link check
  prints a strange "binary" address (0xf3f0, 0x1f3f3cc, 0x202d43b0, 0x2df440) whenever scheduling pairs the wrong `lui` with a `lwc1`; the retail pairs give
  the plain address (`lui 0x2C` plus a negative lo half). Read the retail pair, never the LINK value. Results: bevy_player_input_from_pad_cm 294 to 12
  (one case left: the six instructions from `mfc1` to the second `sqc2` in jts 20, VU0 registers swapped; the `uFull = 1.0f` local was a literal local the
  cleanup rules flag, inlining it kept 12), LoadMovieCharacter 206 to 17 (761 of 761 instructions), sceCdRead 91 to 58 (one extra callee-saved register),
  SetJtJtcs 566 to 163 (545 instructions against 523: gcse PRE keeps `%hi(g_2dded0)` in `$s5` across the tail; no legal C form stops it; its headers went in
  (2bfffbb4: `lo.h` slot 38 `SetPosMatFromLo(LO *)`, `jt.h` `psm` at 0x1028, 16 `sly.h` fields; full image still proves) and the draft is the registered 163),
  UpdateDysh 146 to 47 (needs a shared quad-to-quad `pextlw` helper measured on a second function: the worker's own `InterleaveQuads` asm cannot land),
  FJtAllowsGadget unchanged at 85 (retail 185 instructions, ours 176: `bne` forward with an inline `b epilogue`, both `lui` hoisted before the branch).
  What worked on LoadMovieCharacter and is worth reusing: block-scope locals (GCC 2.95 shares slots between blocks); an empty `CStackFrame` class with
  a real constructor and destructor (retail's reads no field, so it is 1 byte and cannot reuse a freed slot); a union for a vtable-call output buffer
  so it shares a slot (`VU_SCALE`); `case 0: case 1:` labels for a jump table that starts at 0; an empty `case -1:` for retail's branch tree; VU1 entry
  points are relocated `%hi`/`%lo` pairs, so they stay `extern char VU1_ENTRY_xxx[]` with an address in `symbol_addrs.txt`. 23 provisional symbols went in
  (d81c5684); three drafts were adopted (72e4729f).
- [x] **The five one-word opcode near misses (2026-11-15).** Two are not functions: func_0023C7B4 (`ld $s0; jr $ra; addiu $sp`) is the 12-byte tail of `__moddi3`
  (0x23C158, registered at 1628 bytes) and func_002488B8 the tail of `__ieee754_powf` (0x248038, registered at 2176: 0x248038 + 2176 is exactly 0x2488B8, so powf
  is really 2188 bytes). In both the previous chunk ends without a return and falls into the tail; `boundaries.py` only finds crossing branches, not fall-throughs
  (a broad fall-through scan gave 762 candidates, mostly known fragments, so it needs a better test before it is worth running). Landed as hand merges
  (4be8a043, `config/matching/merges.tsv`, image still proves): both, plus seven more tails found by re-judging the 8 `stale` near misses of score 1 (all 2 to 3
  instruction `jr $ra` stubs whose previous chunk ends in an `ld` or `lwc1` restore without a return): snd_SendIOPCommandNoWait, `__throw`, `__rethrow`,
  func_0023F3D8, func_0024A0E8, `__ieee754_log` (1264 bytes, not 1252: its draft moved only 351 to 350, the size was not its problem), func_002542B8; the
  eighth, func_0023B21C, follows a function that ends in `jr $ra` and stays a stub. The four other `stale` rows (UpdateJtLootSave 13, SolveDzg 47,
  StoreAudioModeInSave 11, UpdateAmb 32) score exactly their manifest values: nothing was hiding. The other registry/manifest size gaps are padding: memmove 252 against
  440 is memmove plus the next function memset in one source, CploFindSwObjectsByClass and GetXfLocalRateMatrix are followed by 8 and 16 byte `fragment` rows. The other three: func_00236FD8
  (SDK, `bnel` in retail, `bnez` in ours) and GetJtCpdefi (`bc1f` in retail, `bc1fl` in ours) took 12 and 10 compiles each from workers without moving off score 1;
  `__ieee754_fmodf` (`bnez` against `bgtz`) is the libm item above. What was learned about the likely-branch choice in gcc 2.9: a store written before the branch
  fills the slot as a plain branch; the same store written only in the nonzero arm is not moved into a `bnel` slot, the compiler copies the value into `$v1` and the
  code diverges at the branch (func_00236FD8); a float add written inside the `else if` fills the slot of `bc1fl`, while the same add as a named local before the
  compare gives `bc1f` but swaps the `lo`/`hi` registers, about 16 words off (GetJtCpdefi). No plain-C form found for either: a wall of the delay-slot filler,
  not a wording problem; try the permuter (`make search`) before more hand variants.
- [ ] **func_00259AC8 (hand-written? no).** Not in `handwritten_asm.txt` and not a blocker: the unset `$v1` it stores is an uninitialised local, and a
  `volatile` 32-bit field written three times gives retail's three stores. With a `unsigned long` local and return the tail (`ld`, `dsrl32 28`, `andi 1`)
  matches and the score is 11. Still different: retail copies `$v1` to `$v0` first, puts a `nop` after every instruction and does the stores before the
  load. The `nop`s appear in no other function (scan: store, nop, store to one address). The `volatile` needs `// volatile-ok:` naming the register block, which
  is unknown. Draft in `work/scratch/e2b_sonnet/func_00259AC8/w2.cpp`; stop at about ten compiles (used 3).

## 1. Scheduling

Mechanisms: [scheduling.md](toolchain/scheduling.md).

Near-miss names below are in nonmatching/MANIFEST.tsv at the score shown; diff kind NOT checked, classify first. Source: docs/toolchain/scheduling.md.

- [ ] **Dump sched1 for one near miss first**: add `-dS -fsched-verbose-6` as `extra` to `compile_unit.compile_assembly` (or hand-run the same ee-gcc command with the flags before `-S`); read `Ready list` and the `prio` column. Fits any `order` diff (same words, other order, one block). Measure: do the dump files appear (`.sched`, `.sched2`)? Try on a score-1/2 entry such as RefOpVectorRadianNormal (1), BuildXfAngularRateMatrix (2) or FAddSearchCand (2). Signal: two ready insns tied on priority in the diff's block.
- [ ] **Statement order to fix a LUID tie**: swap the order of the two statements producing the swapped loads/subtractions (name the term retail loads first as a local). Fits two swapped loads, same registers. Measure: `python3 scripts/matching/try.py` before/after, or `permute.py` on `/*P*/` marked lines. Signal: score drops by the swapped pair; if three orders give the same code, read the dump (ready-cycle effect), do not stop.
- [ ] **Single-assignment rewrite of an in-place clamp**: turn `v = lo; v = hi;` into an inline returning clamp (or the reverse when retail has the birthing raise). Fits float clamp near misses with an add/load swapped into a neighbour's `$fN`. Measure: `regalloc.py ADDRESS SOURCE` before and after. Signal: the diff's pseudo changes register; watch the one extra copy insn (and a spill slot shifting).
- [ ] **Read a member into a local, or re-read it per use**: both directions on a loaded field around a call or a division. Fits a field load issued earlier or later than retail's, same instruction count. Measure: `neighborhood.py` one-edit space includes it; or edit by hand and `try.py`. Signal: load moves across the neighbouring op; CSE may merge re-reads into one load (check count).
- [ ] **Register-count nudge for a global-alloc swap**: add one reference (assign in both arms instead of `||`, or reuse a variable once more) when two pseudos swap registers with identical code. Fits `registers` diffs where regalloc.py says global-alloc ordered them. Measure: `regalloc.py` reports refs and span; compare `floor_log2(refs)*refs/life` of both pseudos by hand. Signal: swap resolves with no other word changing.
- [ ] **Name a by-value helper's temporary just before its use**: for functions using `vu0inline.h` helpers where a slot store comes too early or late. Fits near misses with a `sq`/`sw` to a frame slot moved relative to a load. Measure: `try.py`. Signal: the single store moves; others stay.
- [ ] **Stale-link check in sched2**: when two argument loads before a call are swapped (delay-slot candidates), compare how each helper (asm output to a pseudo vs hard register) is used. Fits a swapped pair of `lwc1`/`mtc1` before `jal`. Measure: `-dS` dump `.sched2` forward-dependence table, dependents count per load. Signal: a count differing by one explains the order.
- [ ] **Look for a deleted computation**: an address built long before its reader, a `lui` hoisted early with no visible use, or a data entry no code reads. Fits argument setup issued in the wrong block. Measure: grep retail's data around the table for unreferenced entries (`rg` over the disassembly), then try the unused computation (only if the original plausibly had it, per AGENTS.md). Signal: block boundary moves, score drops by the block.
- [ ] **Classify the near-miss pool by order-only diffs**: run `classify_diffs.py` on the 46 entries of score 1..6 (count verified: `awk` over MANIFEST.tsv) and queue only `order` and `registers` kinds for dumps; skip `code`. Measure: `classify_diffs.py` output counts. Signal: a shortlist where scheduling is the plausible cause, so the dump work is not spent on code differences.
- [ ] **Add a sched1-order oracle to regalloc.py**: it already notes spans "in sched1's order, which can differ"; add a flag that prints the `Ready list` of the block where a pseudo's span differs. Measure: run on three known near misses and compare with a hand read. Signal: the tool names the tied pair, so section 4 of the doc becomes one command.
- [ ] **Port a minimal sched1 replay**: model priority, REG_WEIGHT, class, dependents, LUID on the `.combine` insns of one block and compare with `.sched` output. Fits only after the dump idea shows a hit. Measure: agreement with the real `.sched` insn order on 20 blocks. Signal: >90% agreement before using it to search orders.

## 2. Aliasing and memory order

Mechanisms: [alias-and-memory.md](toolchain/alias-and-memory.md).
Scores below are from nonmatching/MANIFEST.tsv; symptoms of each function NOT verified (run classify_diffs.py first). Commands run from repo root with `.venv/bin/python`.

- [ ] **Flag-flip rewrite for mutate/neighborhood**: add rewrites that change a memory access's alias flag without changing meaning: `p->f` <-> `*(T *)((u8 *)p + off)`, global `D` <-> `D[0]`, global scalar <-> member of a struct at the same address (extern only). Fits near misses whose diff is the same words in a different order around a store (load above vs below). Measure: add to scripts/matching/mutate.py, `scripts/matching/neighborhood.py --batch` on score 1-4 sources. Signal: score drops on order-only diffs; count how many of the 31 score 1-4 entries move.
- [ ] **Declare-pointer-once**: where retail shares a pointer load across a loop or several uses and ours reloads (cse1 duplicates), add one declared pointer local set once per loop. Fits "extra lw of the same field" diffs. Measure: `scripts/matching/try.py ADDRESS SOURCE`, then `regalloc.py ADDRESS SOURCE`. Signal: the duplicate load disappears, score drops by the reload count.
- [ ] **Use the member, not the local alias (`Mat *frame = &self->rot`)**: replace a local pointer/reference to a sub-object with direct `self->sub.field` uses. Fits diffs where loads wait behind stores in ours but rise in retail. Measure: `try.py`. Signal: loads move up past the frame stores. Candidate probe: `BuildXfAngularRateMatrix` (score 2) and `SetVectorCylind__FP6VECTORfff` (score 4), only if their diffs are order-only.
- [ ] **Read-the-pointer-first**: move a pointer field read to the top of the function when retail loads it before the first frame stores. Fits near misses where a single `lw` sits after a run of `sq`/`sw` in ours. Measure: `try.py`, `permute.py` with the line marked `//P`. Signal: one word moves, score drops by 1-2 (target: score 1-2 entries such as `RefOpVectorRadianNormal`, `GetJtCpdefi`).
- [ ] **Scalar global instead of cast read (and the reverse)**: for a global read through `*(T *)&D` or an array, try a plain scalar declaration; on a miss try `D[0]`. Both directions occurred in Sly 1. Fits "global load below stores" and "global hoisted when retail waits". Measure: `try.py` per variant; note the `extern` must keep retail's address (AGENTS.md data rule). Signal: the global's load changes position.
- [ ] **Store-order search plus alias flag**: run `permute_stores.py --min 1 --max 4 --budget 30` on each member/cast-offset variant of the same source (two sources per function), since order search alone cannot cross a flag change. Fits functions where `permute_stores.py` already found nothing. Measure: `.venv/bin/python scripts/matching/permute_stores.py --min 1 --max 4 --budget 30 <addresses>` on the cast variant. Signal: a variant that scores lower than both alone.
- [ ] **Expanded-stream check for inline args**: rewrite a call whose arguments mix inline helper calls and plain memory reads so the plain reads are first/last (inline args expand before plain refs). Fits diffs where operand loads sit on the wrong side of a vector/slot store (vector functions: `UpdateEmitter__FP7EMITTERf` score 2, `AdjustMurrayNewXp` score 3, if vector code). Measure: `try.py`, `neighborhood.py` declaration orders. Signal: loads cross the store.
- [ ] **Weight-slot cast form probe**: where retail stores a 128-bit temporary last (in a call's delay slot) and ours first, replace the local temporary with a type-changing-cast reference argument (`f((s128)r)`) in the shared vu0 helper. Fits delay-slot-store diffs in vector code. Measure: first prove a scalar slot is needed with a one-off `volatile u128` probe (not landed), then `try.py` the cast form. Signal: store moves to the delay slot; frame size unchanged.
- [ ] **Compiler-specific for SDK: union member on a packet word**: in the Sony 2.9 range, put the packet word into a union and keep the id in a local (alias set 0). Fits SDK near misses (`sdk/` sources: `sceMpegInit` score 2, `func_00236FD8` score 1, `func_0023A668` score 2) with store/load order diffs. Measure: `TRY_ASSEMBLER=sony29 .venv/bin/python scripts/matching/try.py ADDRESS SOURCE`. Signal: order diffs vanish; **measured here** needed first on one case because Sony 2.9 alias sets are only known from Sly 1.
- [ ] **Callee-signature and param-order probe for order diffs**: a prototype with an extra or missing pass-on parameter, or changed parameter order, alters sched1 candidates. Run `callee_sigs.py arity` plus `rules.py` dummy-parameter rewrites on order-only near misses. Measure: `.venv/bin/python scripts/matching/callee_sigs.py arity`, then `try.py`. Signal: argument-move words reorder.
- [ ] **Flag dump to classify near misses**: dump RTL with `/s` and `/f` for one near miss and its retail-shaped variant to confirm the mechanism on SN 2.95.3 before any search. Measure: compile with the build's own flags plus `-dS`/`-dr` via compile_unit.py (needs a toolchain run, so for the lead). Signal: differing flags between the two sources equal the schedule difference; record **measured here** in alias-and-memory.md.
- [ ] **Class-wide sweep by diff symptom**: use `classify_diffs.py` to pick every "order" near miss (score 1-6), then run ideas 1, 2 and 6 as one `neighborhood.py --batch` pass instead of per function. Measure: `.venv/bin/python scripts/matching/classify_diffs.py` then `neighborhood.py --batch`. Signal: hit rate per rewrite, kept in the tool's log; stop a function at about ten compiles (AGENTS.md).

## 3. Loops and hoisting

Mechanisms: [loops.md](toolchain/loops.md).

Scores below were read from nonmatching/MANIFEST.tsv; symptoms (hoisted constants, register sets) are NOT verified for any function. Check the diff in work/matching/diffs/<ADDRESS>.txt first.

- [x] **Probe whether the compiler has the vf0-NN family**: run `cc1plus` help or compile one VU0 source (e.g. one in config/us/vu0_regs.txt) with `-mvu0-use-vf0-30` and `-mvu0-use-vf0-31` through `scripts/build/compile_unit.py --flags "-mvu0-use-vf0-30"` (check how it combines with VU0_FLAG first: both would be passed, last may win). Fits: any prerequisite for the ideas below. Measure: the compiler either accepts the flag or errors; compare the assembly of one loop with `-dL` at 15 and 30. Expected signal: accepted flag and a changed "moved" count at the same loop. **Result (2026-11-14):** our SN compiler accepts `-mvu0-use-vf0-NN` for any NN and ignores the number: 7, 15, 16, 30 and 31 give identical scores on all 1,051 sources. The spelling `-mvu0-use-vf0-vf30` and `-vf31` act like the numeric forms; `-vf1`, `-vf5` and `-vf15` do nothing.
- [x] **Sweep vf0-NN on constant-hoist near misses**: add variants `vu0-15`, `vu0-30`, `vu0-31` (BASE + [flag]) to `VARIANTS` in `scripts/matching/flag_sweep.py` (or a private copy writing to work/matching/ so the repo script stays unchanged), run on `tried` sources whose diff is `immediate`/extra `li`/`lui` or a different saved-register set per `classify_diffs.py`. Fits: diffs that are only hoisted constants or register order in a loop. Measure: `python3 scripts/matching/flag_sweep.py --out work/matching/flagsweep_vf.tsv` then `scripts/matching/flag_report.py`. Expected signal: a drop in score at one NN on several functions in the same module (a threshold effect), flat everywhere else. A hit is a lead for `function_flags.tsv` only when it reaches 0 and `make elf` holds. **Result (2026-11-14):** `scripts/matching/flag_sweep.py` now has `vf7`..`vf31`, `vfv30`, `vfv31` and `movables` variants and `--variants`. Of 918 unmatched sources the flag improves 25 and worsens 30 (best 59 to 6 at 0x12F2A8, 27 to 6 at 0x20F7E0, 47 to 16 at 0x17D6C8, none to 0) and changes 0 of 300 matched controls; `-fmove-all-movables` improves 29, worsens 64, changes 1 control. Gains are scattered, one per module: no per-file candidate. Not a lever to chase.
- [ ] **Sweep controls first**: run the same vf variants on 300 matched non-VU functions (flag_sweep `--controls`). Fits: deciding whether a vf change is noise. Measure: count matched controls that break per NN. Expected: if over a few percent break, the sweep is a poor signal; the 0.4% from `-fmove-all-movables` is the yardstick.
- [ ] **Test `-fmove-all-movables` on loop near misses already listed in vu0_regs**: `0x141640` GetJtCpdefi (score 1), `0x1467A0` (score 2), `0x159C80` UpdateEmitter (score 2, 1208 bytes) are in MANIFEST at low scores (the first two are in vu0_regs.txt). Try `python3 scripts/build/compile_unit.py` with `--movables` (or `--vu0 --movables`) through `try.py` with the env flags. Measure: `TRY_VU0=1 .venv/bin/python scripts/matching/try.py 0x159C80 <source> --quiet`, then with the movables variant in `COMPILE_FLAGS`. Expected: score falls to 0 if retail hoisted what the threshold refuses; the two existing members of move_movables.txt went 62 to 0 and 2 to 0.
- [ ] **Read the loop with `-dL` for near misses with a different saved-register set**: compile by hand with `-dL` (and `-dl -dg` as `regalloc.py` does) and compare "N real insns" and "life N" against the threshold (79 / 158). Fits: near misses where retail hoists a constant ours reloads, or ours uses fewer callee-saved registers than retail. Measure: grep "moved|not desirable" in the dump. Expected: "not desirable" with insns just above the threshold identifies a body that is a few phantom insns too big; then try section 3 levers.
- [ ] **Cut phantom insns**: remove by-value `Vec` copies (use a reference or pointer parameter, a `const f32&` for a global) in loops that have `not desirable` lines. Fits: loops whose body is just over 79 insns (e.g. by-value vector copies, sign_extend). Measure: `try.py` score before/after plus `-dL` insn count. Expected: insn count falls and the hoist appears. Keep only wordings the original plausibly had (AGENTS.md tie-break: typed member or reference over cast offsets).
- [ ] **`const f32& w = D_xxx;` for reloaded globals**: for near misses where a global float or its `%hi` is reloaded each iteration and retail loads once. Measure: `try.py` score and the preheader lines. Expected: the `lui`/`lwc1` moves before the loop. Must be plausible original code, not a variable that only moves a register.
- [ ] **Index form vs running pointer**: for `for (i < n)` loops with `i*sizeof` offsets, try `array[i]` versus `p++`/`&array[n++]`. Measure: score; strength-reduction differences show up as extra or missing `addiu` in the loop increment. Expected: either form removes a per-iteration multiply and matches retail's stride arithmetic.
- [ ] **Do/while shape pairs**: for loops with a block-layout diff (branch at top versus bottom), try `while (1)` versus `do { } while (1)` and `for (;;)`. Measure: score. Expected: the loop-test branch moves; cheap, one compile each. Do not use `do { } while (0)` outside a macro (AGENTS.md).
- [ ] **Run-once-loop macro audit**: grep matched src/ for functions sharing a statement pair that retail wraps in a loop note (alignment `.p2align` or a `blez` over straight code in retail). Fits: near misses with a lone extra/missing alignment or a branch over straight code. Measure: only if the same macro shape exists in two or more functions; define it as a `#define ... do { ... } while (0)` in a header and judge with `try.py`. Expected: allocation order shifts as in `sly1:func_00130C58`; skip unless the second user exists.
- [ ] **Threshold-per-unit evidence**: for functions in a whole file that sits between matched neighbours and keeps one near miss, test whether another NN explains it before suspecting a file boundary (lessons.md: a cut needs data evidence). Measure: compare the score at 15 and 30 for the whole file via `make_whole_files.py` style build in a scratch dir. Expected: if one file flips at a different NN, record as a finding in `function_flags.tsv` notes; do not split the file.

## 4. CSE, PRE and the early %hi

Mechanisms: [cse-and-pre.md](toolchain/cse-and-pre.md).

Measure with: `.venv/bin/python scripts/matching/try.py <draft>` (score N), then `scripts/matching/regalloc.py` / `classify_diffs.py` for the diff shape. Dumps (`-dG -dl -dg -da`) only through compile_unit.py's path, never a hand compile. Every landing form must pass AGENTS.md first.

- [ ] **goto back edge for the %hi-across-call functions (first)**: in a draft of UpdateCmLast and UpdateJtLootSave (the two "Update" ones, most likely to hold a compare; verify by reading the draft) give the table store a block that begins with a used label that cse1 folds away:
  ```cpp
  if (table->field != value) {
  again:
      table->field = value;           // or the save-call region
      if (table->field != value) goto again;
  }
  ```
  also the variant with `again:` before the first test. For SetGameCoins, SetClueFound, StoreAudioModeInSave and CreateSwSavePaths (no compare in the draft) the shape does not apply directly: first look in retail's disassembly for a second path using `%hi(B_003D4A60)` (a result check, a retry) and mirror it. Fits: near miss whose only diff is `lui` placement / `move aN,vM` of a `%hi` in a delay slot / full address in the saved register. Measure: try.py score before/after; `-dG` to see the `high` expression gets a second occurrence. Expected signal: score drops to 0, or `lui` moves above the first use with `%lo` added after the call. Caveat: the goto is doubtful as original source (Sly 1 says so); a 0 is a finding to rule on, not an automatic land.

- [ ] **Probe with a real second use first**: in StoreAudioModeInSave, case 3 already matches and case 2 does not (its draft comment). Diff the two cases' source: case 2 declares `SAVE *save` before `path`. Try the case-3 ordering plus a second read of `B_003D4A60` after the call in case 2 only to learn if CSE1 reuse is the cause. Fits: `%hi` kept vs full address in `$s0`. Measure: try.py; expected: score 11 to the case-2 half only. Diagnostic, not a landing form.

- [ ] **Inline helper with pointer parameter instead of reference/by-value**: where a saved register holds `sp+N` or an address retail rebuilds (sly1 cases 71238, 1701B0, 17e710). Rewrite the CRef/Vec helper to take `T *` and pass it unmodified. Fits: saved register holds frame address, extra `addiu aN,sp,N` after a call. Measure: try.py + regalloc.py. Expected: the saved-register diff vanishes.

- [ ] **Reference-returning accessor returns plain memory**: for `Q()`-style helpers, `return *(u128 *)&(s128)r;` so the use is memory, not `&x`. Fits: frame address PRE'd across a call in vector code. Measure: `-dG` shows no `plus fp N` entry; try.py. Expected: fewer saved registers.

- [ ] **Solve T from retail's slot order**: when two spilled frame addresses or PRE'd addresses swap (register or slot order only, regdiff says `registers`), compute (13258+R+C) mod T for candidates and pick the Vec/`u128` copy or insn count that reverses their bucket order. Measure: `-dG` bucket count; try.py. Expected: swapped pseudos/slots flip. Must be verified on SN 2.95.3 first: **measured here** only after that probe.

- [ ] **`for (i = n; --i >= 0;)` and count-down forms**: for loops where the bound is reloaded each pass or the init order is wrong. Try the count-down and the `for (i = 0; i < 8; i++)` count-up forms. Fits: loop bound `lw` inside the loop, init `li` order. Measure: try.py over both forms (tsearch-style). Expected: reload leaves the loop body.

- [ ] **Empty second `case` in a switch**: for a `switch` whose skip edge shares a block with a computation (`addiu` in a `bnez` slot). Add the empty case that retail's jump table shows. Fits: critical edge insertion in the wrong predecessor. Measure: try.py and a diff of the branch slots. Expected: insn leaves the slot.

- [ ] **Single `last = c;` after a join**: for list/array walks that read the original variable instead of the copy. Fits: walk register differs, same instruction count. Measure: regalloc.py names the copy. Expected: copy kept alive past the join.

- [ ] **Store and test written in each arm**: for a variable set in both arms then tested after; write the test inside each arm (lessons.md already notes this works). Fits: hoisted/shared test and branch-likely differences. Measure: try.py. Expected: branch shape flips.

- [ ] **Loop form as a block-boundary lever**: when a near miss differs by one `nop` before a label (aligned loop label) or by two registers swapped between a counter and an address, compare `while` against `goto` back edge: loop notes give the aligned `nop` and raise counts inside the loop. Fits: 4-byte size difference at a loop label. Measure: try.py size and `-dl` register counts. Expected: `nop` and register swap move together.

- [ ] **Diagnostic only, ASSERT(0) / empty do-while**: use once on a draft in a scratch copy to learn whether a missing loop note is the cause (reload after a returning `if`, sly1 183668). Never land without the maintainer's ruling (AGENTS.md: no artificial barriers). Measure: try.py; expected: reload disappears, then look for the real source cause.

## 5. Stack, reload and allocation

Mechanisms: [stack-reload-allocation.md](toolchain/stack-reload-allocation.md).

No Sly 2 function is named: none was checked against MANIFEST.tsv. Pick candidates by diff symptom.

- [ ] **Brace-initialiser / field-offset-order check**: for a near miss that fills a static or local record with constants, rewrite as `static T r = { ... };` with fields in offset order (not the order the code reads them). Fits: retail memsets then stores; stores of one record interleaved with another's; "two `%hi` in one cycle" walls; a union member at a group's first offset. Measure: `.venv/bin/python scripts/matching/try.py ADDRESS FILE.cpp`, then grep `-dr` for `(clobber (mem/s:BLK`. Expected: score drop to 0 or a single reordered store pair.
- [ ] **Reload-rotation check via `Spilling reg`**: for near misses where one reload uses the wrong GPR (e.g. `a0` for `v0`) and later reloads are all shifted, keep the dumps with `regalloc.py ... --keep DIR` and `grep 'Spilling reg' DIR/*.greg | sort | uniq -c`. A register spilled exactly once is the culprit; find that insn's pseudo in `.lreg` and change its use (a copy through a local, an `"=&r"` helper operand). Expected: one fewer distinct spill register and a rotation that matches retail.
- [ ] **jump.c clamp form**: where retail has `li K; slt t,K,c; movz/movn` write `s32 v = K+1; if (c < K+1) v = c;`; where retail has `slti`, write the GE form. Fits: diffs that differ only in `slti` vs `li`+`slt` and movz/movn polarity. Measure: try.py on each of the four forms (see doc section 6). Expected: whole clamp matches or the branch (`beqzl`) form is excluded.
- [ ] **Flag as a value**: replace `if (a && b && c) flag = 1;` with `s32 flag = a && b && c;` where flag and a neighbouring register swap v0/v1. Measure: try.py, regalloc.py allocator column. Expected: swap disappears (sly1 case func_001BC978).
- [x] **Frame hole accounting** (2026-11-15, results in section 0: the empty `VECTOR local` frames matched, three open functions 0x10 short): for a frame shifted by exactly 16 after some offset, run `scripts/matching/frame_diff.py` and simulate which earlier block's local was bigger (inline frame, by-value result slot). Try the struct type retail implies. Expected: all later offsets align at once.
- [ ] **Move a variable's refs to flip a ranking**: for two swapped saved registers with identical code, use regalloc.py's priority text; add or remove one use, or split a variable. Expected: swap resolved; if not, record NEAR.
- [ ] **Loop counter of its own**: where an earlier loop's counter shares the outer variable's register, declare a separate counter for the earlier loop. Measure: try.py. Expected: saved-register assignment changes.
- [ ] **Member vs offset access for reload presence**: if retail reloads a field after a store and ours keeps it in a register (or reverse), switch between `m->flags` and `*(s32*)((u8*)m + N)`. Expected: reload appears or disappears; check against lessons.md section 2 first.
- [ ] **Window boundary in very long blocks**: in a block over 1001 insns where a constant is shared in one part and rematerialised in another, move a statement across the 1001-insn CSE window boundary (counting from `-dc` insn numbers). Expected: constant register changes; fits only functions with multi-thousand-insn blocks.
- [ ] **Named stride to swap v0/v1**: `s32 slotSize = sizeof(T);` instead of a repeated expression where a reloaded temp swaps v0/v1. Expected: swap resolved at 1 compile cost.

## 6. VU0, MMI and builds

Mechanisms: [vu0-mmi-and-builds.md](toolchain/vu0-mmi-and-builds.md).

Scores are from nonmatching/MANIFEST.tsv; kinds from config/us/inline_functions.tsv (all listed names are in it unless stated). Measure with `.venv/bin/python scripts/matching/try.py <source>` (score N) and `scripts/matching/regalloc.py` for register diffs; after any shared-header change rebuild every user (`make unit UNIT=<module> PROGRESS=0`, then `make elf PROGRESS=0` for the byte gate) and compare scores before and after. Nothing here was run.

- [x] **"*r" on the lane reads**: change `"r"(q)` to `"*r"(q)` in `LaneX` (and try `LaneZ`, `LaneZInGeneralRegister`, `LaneYInGeneralRegister`) so regclass adds no GPR preference and reload emits retail's `qmfc2` for a `QW` that a `"j"` helper produced. Fits a near miss whose diff shows the VU product in the wrong `vf` register or a `qmfc2`/`mtc1` pair using other GPRs than retail, with the sqc2/store a cycle off. Candidates to read first: `func_001467A0` (score 2, uses `DotProduct` then a lane read), `HandleGadgetObjXps` (2), `UpdateEmitter__FP7EMITTERf` (2), `GetJtCpdefi` (1). How to measure: edit the one header line, rescore these four plus every matched user (a matched function that moves is a regression; revert). Ruling: none (a constraint on an existing helper, no new asm), but note it in inline-asm-helpers.md if it lands. **Result (2026-11-14):** tried on `LaneX` only: of 91 sources that use LaneX/LaneZ it broke 3 matched controls (func_00155AE0, SetSearchState, GoalJump_Activate: 0 to 12, 10, 11), improved one near miss (UpdateJtActivePipe 62 to 56), worsened one (UpdateSearchBeh 24 to 36), and left func_001467A0 at 2. Reverted. The constraint helps Sly 1's `ToFloatMoved` because their helper holds only the `mtc1`; ours does not.
- [ ] **"+j" tie on ScaleByReciprocalX**: write the vector input as `"+j"` or `"0"`-tied only on the `v` operand (result takes the vector's register, as retail does) while keeping the divisor first in the operand list. Fits a near miss where the chain and operand registers match and only the result register differs: `BuildPlainBlend` (score 6, size 336). The helper's comment records `"0"` made it worse; try `"+j"` with a local copy so that `v` is not clobbered when still live. Measure: rescore `BuildPlainBlend`, then the other two users the header names (`AddLaserCustomXps` is 102 in the manifest, so treat it as a different problem). Ruling: none if the asm text and instruction count stay the same.
- [ ] **Priority tie on ScaleAddX**: same experiment as above on `ScaleAddX`'s `a` operand (`"+j"`), the form Sly 1 used on `MulAddX2`. Fits a near miss whose diff is only the result's `vf` register after a `vadda`/`vmaddx` pair. Users in comments: `StartNextSeqnodeRecord`, `GoalBrain_FHandleMessage`, `SetJtState` (all kind `vu`; check their manifest rows or src/ first, since matched users must not move). Measure: rescore all users. Ruling: none.
- [ ] **Second-stage splat helper**: add a `QW`-input `pextlw` helper (`InterleaveLowWordsOfQuad`, one instruction, `"=r"` with the input allowed to share the output register) so a one-float broadcast is two one-instruction helpers, the first writing its input's register. Fits `mmi` near misses whose diff shows an extra `move` or two `pextlw` into different GPRs: `Mount_Update` (score 59, `pextlw` + `pcpyld`) and `SetVectorCylind__FP6VECTORfff` (4, kind mmi). First count retail's splats (grep the disassembly for `pextlw t,t,t` followed by `pextlw r,t,t`); the header rule asks for use in more than one function. Measure: `try.py` on both, then record the helper's users in inline-asm-helpers.md. Ruling: none (one instruction each).
- [ ] **FromFloats as a single asm (ask first)**: three `mfc1`, `pextlw`, `pcpyld` in one asm with `"f"` floats, because separate `mfc1` get hoisted by sched1 and change which FPRs the floats take. Fits a near miss where the FPR numbers of three scalar inputs differ from retail by a rotation, and the `mfc1` order differs: look at `Mount_Update` and any near miss that currently calls `QuadFromFloat` three times. Measure: write the helper in a scratch copy of the header (never in include/ before the ruling), rescore. Ruling: **needs one** (multi-instruction, non-volatile, with an output, not an ACC/Q chain).
- [ ] **mfc0 and ei helpers for system blockers/near misses**: add `ReadCop0Status` (`mfc0 %0,$12`, `"=r"`) and `SyncAndEnableInterrupts` (`sync; ei`) only if retail has them in several framed functions; `inline_functions.tsv` has 2 `system` entries, `blockers.tsv` 183, so list those with a framed prologue first (`awk -F'\t' '$4=="system"' config/us/blockers.tsv` then read each prologue). Fits interrupt-handler-shaped functions whose only mismatch is the missing `sync`/`ei`/`mfc0`. Measure: `scripts/matching/try.py` on a draft with the helper. Ruling: **needs one** for `mfc0` (a no-input non-volatile asm is CSE'd, but AGENTS.md allows volatile only on barriers); `ei` already counts as a barrier.
- [ ] **lui-carry check in delay slots**: for any near miss whose only diff is one `lui` immediate one lower than retail (`0x1000` vs `0x1001`) in a `jal` delay slot, test the Sly 1 explanation: a constant-address store with a negative low half moved into the slot by ps2eeas drops the carry. Fits hardware-register stores at `0x1000xxxx`. How to measure: diff the assembled word against the `.s` the compiler wrote (`compile_unit.py` output) to see whether the carry was lost in assembly, not compile. Ruling: none to check; a post-pass fix would need one (a tool step like Sly 1's `volatile_slots.py`, for AGENTS.md's one assembler rule).
- [ ] **Loop-head alignment on the libm near misses**: `__ieee754_fmodf` (33), `__ieee754_asinf` (66) and `__ieee754_log10` (78) are in the sdk range; check whether the diff is a `nop` pad before a loop label and whether `-malign-loops=3` is on in the sony29 / sony29-01 flags for them. Fits a diff that is only alignment padding plus the address shift of everything after it. Measure: `TRY_ASSEMBLER=sony29-01 .venv/bin/python scripts/matching/try.py` with the flag set in the probe, and with the bit macro written inside and outside a `do { } while (0)` (macro form only, as `src/sdk/fabsf.c` does). Ruling: none (flags are per source file already).
- [ ] **Exceptions probe for the SDK C++ runtime**: libgcc's `_eh.o` (`__throw`, `__throw_type_match`) is in the image, so the runtime around it may be built with exceptions. Compile one never-returning-call function from the range with and without `-fexceptions` on the sony29 build and compare frames and tail calls (retail: kept frame and `jal`, no tail call). Fits an unmatched SDK function whose diff is `j` instead of `jal` or a missing frame. Measure: `compile_unit.py` per flag, `try.py`. Ruling: none; a per-file flag change is the existing rule.
- [ ] **Vector-local stack slot for weights**: Sly 1 found that a float turned into a vector in retail is stored to a 16-byte slot nothing reads, shared between weights of one expression. Fits an inline-kind near miss whose frame is 16 bytes short or whose `sqc2` count is one low: `SetCmLookAt` (6), `UpdateEmitter__FP7EMITTERf` (2). Try a `QW x[1]`-typed local for the converted float where it is an unused-looking local (note AGENTS.md allows a typed local only where the original plausibly had one; keep it a value the code reads). Measure: `try.py` frame size and `sqc2` count in the diff. Ruling: none if the local is read; a pure slot-sizing local is not allowed.
- [ ] **Fixed-register microprogram, evidence first**: for `RenderGlobsetTree` (`0x1D5808`, 2824 B, kind vu) count the `vcallms` sites and which `vf` registers are read before each (retail disassembly, `awk` for `vcallms`) so a ruling request has numbers: how many functions, how many fixed registers, whether the registers are set by `vmove` or `lqc2` in retail. Fits only the functions in `inline_functions.tsv` with `vcallms`. Measure: a read-only grep of the disassembly; no compile. Ruling: **needs one** before any match using register-variable inputs.

## 7. Results of the round of 2026-11-27

Six Sonnet workers (one per section above) and one Opus worker on the `tie` walls tested these items on about 40 functions; the Opus tie-wall
worker held the best near misses, so sections 1 and 2 ran on 3 to 4 functions each. A strike below means "no gain on the functions tried",
not "the idea is wrong". Reports and variants: `work/scratch/c9/ideas/S1..S6`, `work/scratch/c9/tie`.

- **Hit:** `0x1C9688` 65 to 0 (inline setter in offset order, section 5 item 1); `0x214100` 4 to 0 (a prototype fault, tie-wall pass).
- **Ticked, answered:** the sched1/sched2 dump recipe and the loop dump recipe (docs/toolchain/scheduling.md section 7, loops.md section 5);
  the `-fmove-all-movables` sweep over 43 tie drafts (no gain; `0x1BDA00` is the known per-file flag question); the exceptions probe for
  the SDK C++ runtime (`-fno-exceptions` equals `.c`); the run-once-loop macro audit (one user, no second); the vcallms register
  evidence (only the 0x1C0 program uses high fixed registers; the ruling exists).
- **Struck on the functions tried:** the `"+j"`/`"0"` ties on the VU helpers, a lui-carry check, read-the-pointer-first, use-the-member,
  index form against running pointer, do/while shape pairs, `const` references for loop weights, flag as a value (byte-identical code),
  named stride, member against offset for reloads, a goto back edge with a real second use (diagnostic only: score 32 to 100).
- **Stale, close or rewrite:** the second-stage splat helper (premise gone: `VectorFromFloats3` exists), the FromFloats ruling (done
  2026-11-15), `ReadCop0Status` (no user in game code), "46 near misses" in the classification item (38 by a fresh measure).
- **Still open:** the tie-wall mechanism table (docs: config/matching/walls.tsv evidence columns), `flag_sweep.py` over the 44 near misses,
  `0x1BDA00` as a per-file movables decision, the `const` pointer lever on the hi-only class (the one reached 0 only with a padded local type).
- **Tools:** `tsearch.py` and `sitesearch.py` (docs/contributing/search-tools.md). A batch over the 27 searchable unwalled near misses
  improved 14 (best: `0x221A18` 34 to 15, `0x217058` 45 to 27) and reached no valid 0; the tie walls did not move.
- **2026-11-29, `0x172798` (FAddSearchCand), one function studied slowly:** no lever, a mechanism (docs/toolchain/scheduling.md section 8). The load order before sched1 sets both the issue order (LUID tie) and the VU registers (first-born load gets vf1); retail has them the other way. 12 forms, no change to a shared helper separates the two. The recorded cause of `0x1467A0` was wrong (its difference is a GPR chosen by reload, not the VU load order); walls.tsv corrected. Lead for the next function of the class: a long-lived asm output pseudo tied to one input in local-alloc (the only case where the first-born load got vf2).
- **2026-11-29, `0x224380` and `0x1467A0`, one class studied (c11 worker, not one tie class):** both stay walled, two independent mechanisms.
  `0x224380` is not a reload: local-alloc's false-dependency rule (`fake_birth`/`fake_death`) keeps a block-local word born where its address
  dies out of the address's register (`$v1` for `$v0`); `-fno-schedule-insns2` gives retail's register (diagnostic). Retail has `addu vX; lw vY,0(vX)`
  with Y != X 429 times and Y = X 11 times (ten of them live past their block or returned), so retail's word lives across a block. `0x1467A0` is
  reload rotation (`allocate_reload_reg` from `last_spill_reg+1`): retail has one more general reload taking `$v0`. Quick test for a one-register
  near miss: count the reloads in `.greg` (numbered above the last original insn) and look for one too many or too few; for a load-then-use pair,
  scan retail for the Y = X rate. No other function has the `0x224380` shape. Mechanism text is in walls.tsv.
- **2026-11-29, `0x1A0300` (BuildPlainBlend), one function studied slowly (c11 worker):** walled with a mechanism, no lever. local-alloc ties an asm output (`=j`, no `&`)
  to the first input, in operand order, that dies in the insn; quantities are then allocated by `floor_log2(refs)*refs/(death-birth)`, lowest free register first. For
  `ScaleByReciprocalX(divisor, v)` the result joins the divisor, which wins vf1 over the chain. A duplicated divisor operand (extra weighted ref) gives retail's registers
  (6 to 2) but is a steering operand and breaks `UpdateSeqnodeVjoy`, whose retail result is the divisor's register: no helper order serves both, so the difference is the caller's.
  Reusable: for a one-VU-register near miss, read `Register N in R` in `.lreg`, the refs and the lifetimes, and check which input the output was tied to (docs/toolchain/scheduling.md).
- **2026-11-29, the `VU_VECTOR` temporary idiom and `PlaneDistance` (c11 worker, ~30 compiles, nothing in the tree):** two zeros, `FtndCptnSquishConstraint` (0x223A10) and
  `FObstacleContainsPos` (0x1BC9F0), with a shared `VU_VECTOR` class (`QW m_q`, out-of-line `VU_VECTOR();` = `__9VU_VECTOR`, the 8-byte `func_002564B8`; compiled alone it scores 0)
  and a `PlaneDistance` helper whose two scratch registers are the class objects themselves as asm outputs (`"=j"(products)`, not `"=j"(products.q)`: a member output makes
  expand_asm_operands add a second stack home, which was the 0x70 frame). The lane-x read differs per caller: `FloatFromWord(VectorWordX(...))` for 0x223A10, `LaneX(...) > 0` for 0x1BC9F0
  (LaneX ties to TI_REGS and goes to `$v0` unless local-alloc ties the result to the plane). `AddLightToBspRegions` (24) is walled: retail has a VU-class result and a compiler-emitted
  `qmfc2` next to `mtc1`; neither read gives that. `PruneBsp` has the LaneX shape (unmeasured, draft 171). 19 functions call the constructor, 18 carry the plane block; drafts exist for 8.
  Blocked on rulings, not on matching: every caller but `PruneBsp` is a `vu`-kind permanent blocker in `config/us/blockers.tsv` (reclassification needed), the map must name 0x2564B8
  `__9VU_VECTOR` (compare.py resolves an unknown `__` name to the first `__` symbol: a tool quirk), and the class needs a new `include/vu.h` (RefOpDiv and InitEmitb_file declare their own
  `VU_VECTOR`/`VU_FLOAT`; RefOpDiv switched to vu.h still scores 0). Patches, sources and the scratch symbols file: work/matching/pending/vuvec/ (local).
