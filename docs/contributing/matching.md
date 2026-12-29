# Matching a function

How a function is judged: the score, walls, teams of workers, register allocation and the rulings. What usually fixes a near miss,
lever by lever: [levers.md](../matching/levers.md). Setup: [compiler-identification.md](../build/compiler-identification.md); the assembler step:
[assembler.md](../build/assembler.md). Surprises that cost time: [lessons.md](lessons.md). Tools that search for the fix:
[search-tools.md](../matching/search-tools.md).

Every counted US function has matched since 2026-12-25. The near misses and walls below are dated records; the method still applies to
a PAL difference, a `// steered:` match or a change to a matched source.

## The score

`python3 scripts/matching/try.py <address> <file> [--lang c|c++]` compiles a source with the original compiler and assembler and
compares it with the retail function. It prints `score N` and a side-by-side diff (retail left, ours right).

- **`score` is a count of instruction words, not bytes or a percentage.** Both functions are cut into 4-byte instructions with the
  relocated fields masked, then diffed as sequences. Every block that differs adds the *larger* of the two block lengths (one extra
  instruction in ours: 1; three retail instructions replaced by two of ours: 3). Every call or `%hi`/`%lo` pair that would link to a
  different address than retail's adds 1 (the header says `N link`).
- **0 is a match**: the same instructions, and every relocation resolves to retail's address. Only then does a function belong in `src/`.
- The same number is the `score` column of `nonmatching/MANIFEST.tsv` and the `best` column of the working registry
  `data/matching/functions.tsv` (the lowest score tried). Its `size` column is the size of the function in an older split of the
  executable, so it can differ from the chunk size in `build/splat/asm/` by the alignment padding (or, rarely, a few instructions).
- A score of 1 or 2 is usually one of the levers of [levers.md](../matching/levers.md); a score in the tens is usually a wrong signature or a wrong structure.

The permuter (`scripts/matching/permute.py <address> <file> --write`) tries other orders of independent statements and keeps the
best score. `scripts/matching/judge.sh` is the one-command form for a candidate compiler.

When a function matches, `make src` publishes it, `make elf` rebuilds the image and `make unit UNIT=<module>` must say every
function of the module still links from C. 

## Walls

`config/matching/function_status.tsv` is the list (docs/contributing/function-status.md): address, name, kind (`hard`, `helper`, `soft`), class (`tie`, `toolchain`, ...),
the reason, the evidence, the `unlock` condition and the date it was last reviewed. **Never attempt a walled function without an unlocking finding**
(AGENTS.md); `claim.py init` skips them, and the functions the run history calls exhausted (an open function with 100 runs over 3 arms and 75 since its last progress, measured by replay on the matched functions: computed from
`data/matching/history.tsv`, never stored), and `--unlock` overrides it with the finding named (`lever:<id>` for a measured lever of
`config/matching/levers.tsv`). Add a row whenever a function ends NEAR after its bound. Wave S9 (2026-11-17) spent 14 workers on near misses
that 5 of its own functions' wall rows already described and that earlier waves had run 10 to 50 times: 0 matched by lever, 1 by luck.

Patterns the source cannot reach (record them in the file and move on):

- Hand-written assembly: trapping `add`/`addi`, `$at` used as a general register, MMI and VU0 sequences in delay slots.
  `config/us/handwritten_asm.txt` lists the functions spimdisasm marks as hand-written; regenerate it with
  `python3 scripts/matching/handwritten.py`. A lead dealing out work leaves them out of the pool.
- **VU0, MMI, lane moves and COP0 outside the inline kind.** Remnants, hand-written code and frameless system or MMI functions
  (`config/us/blockers.tsv`) are permanent blockers and stay original assembly. A framed function with such instructions, whatever their
  share, and a frameless VU0 leaf are compiled C that uses the shared helpers (ruled 2026-12-22:
  [../build/inline-asm-helpers.md](../build/inline-asm-helpers.md)).
- A chunk of the split that is a fragment of a larger function (`addiu $sp,$sp,N ; nop` remnants, a single instruction) is a splitting
  question, not a C question.
- A register-allocation difference that three different wordings leave unchanged.
- A delay slot that retail leaves unfilled where ours fills it, with no visible trigger.
- **`ScaleByReciprocalX` result register (2026-11-18, `BuildPlainBlend` 0x1A0300, 6).** Retail: divisor `$vf1`, start `$vf2`, end `$vf3`, `vmulq` result in `$vf2`
  (the vector's register), the scalar `sqc2 $vf1` after the `vsub`. Ours: result in `$vf1`, the `sqc2` before the `vsub`. Measured in the helper
  (`data/matching/include/vu0inline.h`; `include/` is the published copy, edit it only through `export_src.py`): inputs listed `(v, divisor)` gives
  result = v but the divisor falls to `$vf3`, start and end shift down (score 10); `"0"(v)` tied with the divisor first, and `"+j"(v)`, both give the same 10 (the
  tied quantity takes the lowest register). In the source: storing the scalar into the union after the call, or computing `VectorSub` first
  into a local, stay at 6 (sched1 hoists the store above the `vsub` either way). No form separates "divisor lowest" from "result in v's
  register"; the store position needs its own lever. Two more users (`AddLaserCustomXps`, `PresetTarmissAccel`) are far off for other reasons.
- **A single-use address kept as hi only across a call (2026-11-18, wave T5).** Retail puts `lui $s0,%hi(g_savedata)` in the delay slot of
  the `CRef` copy-constructor `jal` and forms the argument later as `addiu $a3,$s0,%lo`; ours builds the whole address in `$s0` before the call
  and moves it (`daddu $a3,$s0,$zero`): one instruction more, three branch offsets one off. Four near misses show it: `SetClueFound` (0x1C7C30, 7),
  `StoreAudioModeInSave` (0x1D54B8, 9), `SetGameCoins` (0x1617E0, 9), `UpdateJtLootSave` (0x143678, 18). Measured without effect: `int`, `char[]`,
  struct and `SAVE` declarations of the global, a `psave` local or parameter, a by-value helper, `&g_savedata` at the call (51 instructions but no
  hoist, scores 8 to 9). Matched `SetVaultOpen` and `FClueFound` use the same global and the same copy and match, but they use the address twice
  (a get, then a set), so the hi is shared: a first lever to test is whether the retail function reads the global a second time. A lever
  that takes one of the four to 0 against that control unlocks the rest.
  Resolved 2026-12-10 by a ruling, not a wording (AGENTS.md "save-data member helper", docs/contributing/exceptions.md): the setters are
  members of `SAVEDATA` (`g_savedata.SetInt(path, n)`, `SetBool`, `SetFloat`; `include/memcard.h`, `include/gamesave.h`) that never read
  `this`, so `&g_savedata` is evaluated early and left as a lone `lui`. Ten functions of the class reached 0 with the one shared body and
  the three matched users were moved onto it (`SetBool` stores its argument as it comes: write `n != 0` at the call where retail has the `sltu`).

## Teams of workers

Several workers (people or AI assistants) can match in parallel; AGENTS.md has the rules. The procedure:

1. The lead picks the functions (`python3 scripts/list_functions.py --status asm --sort size`) and splits them: no two workers
   share a function, contiguous functions go to one worker (they often belong to one class).
2. **Pilot first.** Start two workers on twelve functions each and read both reports before launching the rest. If a third of the lines name
   the same difference (the 2026-11-05 wave N2 sent 40 of 57 claims into one assembler padding difference no source change fixes), stop the
   wave and find the cause; a toolchain question costs a pilot, not a wave.
3. Each worker keeps its sources in its own scratch folder, runs `try.py` until `score 0` or about ten compiles without progress,
   and reports one line per function: `EXACT`, `NEAR` (what still differs) or `SKIP` (why). A worker that runs a make target passes
   `PROGRESS=0` (every worker brief says so).
4. A worker's `EXACT` is not a match. The lead puts each source in place, runs `make elf` and `make unit UNIT=<module>`, and sends a
   function that breaks the build back to `nonmatching/`. A function inside a whole file (`config/us/whole_files.tsv`) has no
   per-function copy in `src/`: `record.py` (`make land`) puts its source into the whole file in place of its `INCLUDE_ASM` line and
   registers it only when the whole range proves again (`make_whole_files.py --land 0xADDR`, `--dry-run` to try); otherwise the file is
   unchanged, the function stays `tried` with best 0 and the run says why (a type or declaration the file already has differently, most
   often). Check it with `make unit UNIT=src/<whole file>`. Workers match as before, one function per source in their scratch folder.
5. Stop and write the best attempt to `nonmatching/` when the code isn't a function (reads registers it never sets, no return),
   is hand-written, needs an instruction C cannot ask for, or three different wordings give the same wrong bytes.
6. Workers use the shared types of `include/` when they exist (AGENTS.md "Preservation first"). A type a worker has to define
   locally carries the function's address as a suffix (`List_11A338`) so files merge without clashes; the lead moves it into a
   shared header (or renames it) when it lands related functions together.
7. **At score 0, read what `try.py` prints after the diff.** `RULES` is check_source.py's verdict (a source that breaks a rule is parked,
   not matched); `WARNING` lines are for the reader. `WHOLE FILE` is a trial merge into the function's whole file, proved and written
   nowhere: `would land`, or the declaration the file has differently. A worker fixes that before saying `EXACT`: it costs the lead a
   landing otherwise. A C++ function in a C whole file lands by turning the file into C++ (`land()` renames it and its
   `whole_files.tsv` row once the C++ text proves). A function the lead merged by hand registers on the next `make land`.

**Which near misses to send workers to (2026-11-12).** Three batches of eight to nine workers, scored by `try.py`:

| Batch | Drafts | Brief | Matched |
|---|---|---|---|
| 1 | score 40 or less, same instruction count as retail | reword toward the registers | 0 of 9 |
| 2 | instruction count or shape differs, score 30 to 110 | list what retail does differently (offsets, widths, calls, arguments, branches) before touching registers | 4 of 9 |
| 3 | flagged by `check_calls.py` | confirm each flag by the argument registers, fix the real ones, then the rest | 2 of 12 |

A draft with retail's instruction count and a low score is a register or scheduling difference: leave it to `make search`. A draft
whose count or shape differs usually has a real mistake: a callee given the wrong arguments, a global read as bytes, a missing
call or iterator, fields in the wrong order. `check_calls.py` (run by `make nonmatching`, table in `build/check_calls.tsv`, shown in
`claim.py`'s packets) lists the drafts whose declarations disagree with matched code; about two thirds of its flags were real. A
draft's recorded score can come from a wrong call: `try.py --record --replace-best` records the honest, higher one.

## Picking work and running a local model (2026-11-06)

- **Only `asm` is open work.** `c` is a function already linked from C in the image and counted (`docs/build/progress.md`, "What is
  counted"); `matched` is a registry match not yet linked; `draft` has a compiling source in `nonmatching/`. A queue built from
  `list_functions.py --status asm` (blockers are left out by default) is the open work. A first local-model run queued the `c` rows too
  and spent about an hour re-matching 173 functions that were already counted. `list_functions.py --limit` caps what it prints: pass a
  large `--limit` and write to a file, not a terminal.
- **A local OpenAI-compatible model works as a worker.** (The loop is a local tool, not committed.) `scripts/matching/agent_loop.py <address> --endpoint http://localhost:11234/v1
  --model <id> --tries 8` (key: `ROGUE_AGENT_KEY=local`), four at a time through `xargs -P 4`. An SDK-range function needs
  `TRY_ASSEMBLER=sony29` in the environment, otherwise the score is the default toolchain's and means nothing for it. Thinking mode
  makes a try several times slower; its `<think>` output is dropped by the loop.
- **The loop writes `data/matching/src/fn/<ADDRESS>.cpp` even when it fails**, over an existing draft. `make land` publishes every
  source in that folder whose registry row says matched, so a rejected draft reaches `src/` and a stale report gets committed. Copy
  `data/matching/src/fn` before a run and restore every function that did not reach 0.
- **Do not edit `config/us/sony_gcc29.txt` or `config/matching/symbol_addrs.txt` while workers run** (the scorer fingerprint changes);
  add the addresses afterwards and run one `make land ONLY="..."`. A registry row whose source path is an old m2c `.c`
  (`data/matching/src/auto/`) keeps being published from that file: point the row at the clean `fn/<ADDRESS>.cpp`, because
  Sony's gcc 2.9 rejects `m2c_macros.h`.
- **A model's source is a draft.** The ones that reached 0 needed hand cleanup every time: no `extern "C"` or a stray `#include`, a
  callee declared with a type it does not have, a local that only holds an argument, and in one case `asm volatile("" ::: "memory")`
  to order a store before a load. Re-judge the cleaned source before landing.
- **8-byte SDK "functions" are mostly not functions.** `addiu $sp, $sp, N` + `nop` is a delay-slot epilogue split off the function
  above; it cannot match alone. The real small ones are wrappers: a tail call (`j target`) compiles from **C** (`--lang c`, gcc
  sibling-call), not C++, which keeps `jal` + epilogue; a function with no epilogue calls a `noreturn` callee
  (`__attribute__((noreturn))` on `exit_thunk`); a `lui`/`addiu` pair before a `j` loads a string or data address.
- **A store followed by a load of an unrelated type is reordered** by gcc's alias analysis (`sh` or `swc1` put into the `jal` delay slot
  with the argument `lw` hoisted above it). Giving the stored and the loaded field the same type (both `int`) keeps retail's order
  (0x256328); with a `short` or `float` store the order stays wrong and the function is left open (0x2562F0, 0x2562B8, score 4).

## Register allocation: what decides a swapped register (2026-11-08)

Read from the RTL dumps (`-dl` local-alloc, `-dg` global-alloc, `-dG` GCSE) of five near misses that were register-only: `HitFx_GIntensity`, `UNoise__Ffff`,
`RefreshSpriteInstance`, `PostEpselLoad` and `FTaskPrerequisitesDone` (the last one a loop-form fix, not allocation). Six integer cases (`0x1733C8`, `0x1C9058`, `0x120548`,
`0x218748`, `0x1A5D98`, `0x13FAD0`) did not respond to any of these and stay in `nonmatching/`. Dump-only compiles cost nothing against the `try.py` budget.

- **sched1 runs before register allocation at `-O2`.** The allocator sees sched1's order, not the source order, so reordering statements often changes nothing.
- **A variable reassigned in its block** (`x = f(x)`, dump: "set 2 times; user var; dies in 2 places") is not taken by local-alloc; global-alloc places it
  later, in a higher register than the short temporaries beside it. Retail's chain sits higher than ours: reuse one variable. Lower: split it into fresh ones.
- **An insn's output takes the register of its first input that dies there.** Operand order is fixed before allocation (`fold` makes `1.0f < t ? 1.0f : t` a
  `MIN_EXPR` with the constant second). To keep a constant first, pass it through an inline helper: `static inline float GMin(float a, float b) { return a <? b; }`
  (`GMax` in `src/new_14d1d0/new_14d1d0_14d470.cpp`, `GClamp` in `include/fbsprite.h`).
- **Global-alloc order is by priority**, exactly `floor_log2(refs) * refs / live length * 10000 * size` (`allocno_compare` in `global.c`, read from the
  reconstruction, [below](#reading-the-compilers-source-2026-12-11)); the lowest free register goes to the highest priority. A short-lived value
  that retail keeps in a lower register is usually read through an inline helper's return, which shortens its live range (`PostEpselLoad`: `GetSaveFloat`,
  `GetSaveInt`; each inlined `CRef` shares one frame slot).
- **A tie goes by pseudo number, and GCSE PRE numbers its pseudos in hash-bucket order** (hash mod `(insn count before GCSE / 2) | 1`; the `-dG` dump prints
  "Expression hash table (N buckets"). Anything that changes the RTL insn count without changing the final code (a helper's return type: `RefreshSpriteInstance`,
  `LerpByte` returns `char`, not `unsigned char`) can flip which of two equal-priority addresses gets the lower register. It is a steering form: say so in the commit.
- **Structure before registers (`UploadSwClut`, score 49 to 0).** Two empty count-down loops in retail were the empty-constructor loops of arrays of a small
  class (`CLR palette[256]`), not wait loops. Separate locals in declaration order (locals take ascending frame offsets in that order; arrays are 16-byte aligned and
  their constructor loop runs where they are declared) gave the frame. A post-increment store of an inline-constructor temporary (`*out++ = CLR(x)`) copies the
  pointer into a register per case and cross-jumping shares the tail; `arr[i].Set(v)` (address as `this`) makes that array the loop's strength-reduction base,
  `arr[i] = v` does not. `static inline int ScaleAlpha(float scale, float alpha)` keeps `scaled * (alpha * 128)` from being re-associated (a steering helper, like `GMin`).

## Reading the compiler's source (2026-12-11)

Source reconstructions of SN 1.36 and of Sony's 2.9 compilers rebuild here and give the same assembly as retail's programs on every unit measured
(1,016 of 1,016 for SN 1.36 `cc1plus`; 410 of 410 SDK-range sources and 150 of 150 assembler objects for each Sony build;
[build/recon-compiler.md](../build/recon-compiler.md) has the numbers, the pins and `scripts/build/build_recon_compilers.sh`). They are **a lab, not the judge**:
a match is still retail's `cc1plus.exe` scoring 0 under `try.py` and `make elf`. What they add is the compiler's own source, so a near miss can be explained
from the pass that decides it instead of searched for by wording.

When to reach for it: a near miss whose last words are a register swap, a scheduling order or a loop-form choice, after `regalloc.py` has said where it differs.

1. **Name the pass.** `regalloc.py` (retail's compiler, `-dl -dg`) says which pseudo took which register and in what order. The reconstruction says why:
   `global.c` `allocno_compare` for the allocation order, `sched1` (`haifa-sched.c`, `-dS`) for the order of independent insns, `reorg.c` for what fills a delay
   slot, `loop.c` for strength reduction and hoisting.
2. **Do the arithmetic before compiling.** The priority of a pseudo is `floor_log2(refs) * refs / live length` (refs and live length are the
   `Register N used R times across L insns` lines of the `.lreg` dump). `floor_log2` steps at 4, 8, 16, so one reference more or less flips an order: refs 4 gives 8/L,
   refs 5 gives 10/L, refs 6 gives 12/L. A wording that does not change refs or live length cannot change the order; do not search it.
3. **Check a candidate wording without spending a try.** `EE_SN_RECON=work/ref/out/sn136` makes `compile_unit.compile_assembly` (and so `regalloc.py`) preprocess
   with retail's `cpp.exe` and compile with the reconstructed `cc1plus` in Docker, with the dumps beside the output. It is about 2x slower than wibo on an Apple
   Silicon Mac, so it is for dumps and for a patched copy that prints what a pass decided, not for the scoring loop.
4. **Score on retail's compiler.** A lever counts when `try.py` reaches a lower score with it, measured against a control like any other lever
   (`config/matching/levers.tsv`). A finding from the reconstruction alone unlocks nothing in `function_status.tsv`.

Worked example, `AllocZpr` (`0x170548`): the wall row called it a sched1 tie. The dump says it is arithmetic: `zpr` has 6 refs over 25 insns (12/25 = 0.480) and `head`
4 refs over 19 (8/19 = 0.421), so `zpr` is allocated first and takes `$s2`; retail needs `head` first. Any form that gives `head` a fifth reference over 20 insns or
fewer, drops `zpr` to 5 references, or lengthens `zpr`'s life to 29 insns flips it; 32 structural rewordings (a locals matrix) changed none of those and stayed at 21
(`data/matching/notes/170548.md`). A second, separate difference remains there: retail's loop top is `sll` before `addiu zpr+12` (reorg moves the `sll` into the
`bnez` delay slot), ours the other way round.

Where the walls were (2026-12-11, all matched since; 153 soft `tie` rows of `function_status.tsv`): about 64 name a register choice, about 49 a scheduling or ordering choice, the rest a mix. The
register ones with a few words left and a priority in their reason are the ones to do the arithmetic on first: `0x14E328` (`pcm` and `icpr`, 15 against 16 refs),
`0x17D6C8` (two hoisted `lui` constants), `0x12F2A8`, `0x1337D0` (a divide constant at 0.333) and `0x15FD68`.

## Rulings

What AGENTS.md allows and bans, in one place (the full list with reasons and dates is docs/contributing/exceptions.md):

- **One-off rewrite pass** (maintainer, 2026-12-22): 60 walled and exhausted functions of kind soft or helper may be queued
  without an unlocking finding, to be rewritten from the disassembly with shared types. It covers this pass only; the walled
  rule of AGENTS.md is otherwise unchanged, and so is every rule on what counts as a match.
- **No inline asm in functions**, no register pins, no empty `asm` with clobbers, no dummy operands, no `"memory"` clobber to order blocks.
  Assembly lives in the shared helpers; the named exceptions, the `// steered:` tier included, are in AGENTS.md "Matching rules".
- **`volatile`** only on a hardware register at a fixed address (0x10000000 and up), through a pointer to a register block (a DMA channel's),
  or on data shared with hardware, an interrupt handler or another thread (a library's semaphore ids and state flags, a field an interrupt
  handler sets), where retail's code reads and writes it as volatile (the rule of sly1-decomp). Outside the hardware range, mark the line
  `// volatile-ok: <reason>` and name the register block or the handler and its address; `record.py` accepts nothing else.
- **A dead local** only as a type the original plausibly declared (retail's frame shows it); never a padding array or an invented field.
- **A callee prototype** is read from the callee's own disassembly: no return type or argument it does not have.
- **Game data** is defined in C only typed and reproducing retail's bytes (`// data-ok:` past 64 words, exceptions.md); otherwise it is
  referenced with an `extern` at retail's address.
- **One assembler** (`tools/ps2eeas/Ps2EeAs-loop5.exe`: `ps2eeas` with its short-loop constant changed from 6 to 5, docs/build/assembler.md) and one flag set per source file; a function that only matches with something else stays in
  `nonmatching/`.
- **A field that one function reads on an object whose class is a guess** stays out of the shared headers: the source keeps the shared base
  type and reads the field through an honestly named local subclass (past the base's size) or local view struct (maintainer, 2026-11-22;
  `UpdateJtStand`, `ShowReconLinks`).
- **A static inline wrapper written only to move instructions** is refused, even when it reaches score 0 (`RefOpMatrixLookAt`,
  `RefOpMatrixTiltUpright`: their local `CRef` stays; maintainer, 2026-11-22).
- Plain C++ that the original plausibly had is fine: casts, types, statement order, `goto`, a `union` when retail's frame shows two
  locals sharing a slot, a padding-virtual base class to reach a vtable slot.

