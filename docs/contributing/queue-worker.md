# Queue worker protocol

No US function has been open since 2026-12-25, so there is no wave to run today; this protocol is for when functions are queued again.

For an AI worker that claims functions from a wave (`scripts/matching/claim.py`). Your prompt gives `WAVE`, `ID`, `N` (functions to
handle) and `COUNT` (claimed at a time). Read this file, then docs/AGENT_WORKFLOW.md and the "Rulings" and "Fixes that recur" sections of
docs/contributing/matching.md.

You are done when `claim.py done $WAVE $ID $N` prints `DONE`, and not before. It prints `NOT DONE` while you have claimed fewer than `N`
functions and the queue still has free ones. A hard near miss is a `NEAR` line after its compiles, not a reason to stop; a worker that
ends early leaves free functions in the queue.

0. A function in `config/matching/function_status.tsv`, or one the run history calls exhausted (`python3 scripts/matching/status.py show 0xADDR`), is not yours to try:
   `claim.py` does not queue it. If one reaches you anyway, say `SKIP wall <class>` and take the next. A `note` line in your packet's queue output names a
   local note about the function: read it first. Never spend compiles on it without an unlocking finding (AGENTS.md "Never attempt a walled function").
1. Claim: `python3 scripts/matching/claim.py take $WAVE $ID $COUNT --of $N`. It prints one packet per function: asm, best draft and its diff,
   nearest matched sources, your scratch folder, and the exact `try.py` command. Claim again until `done` says `DONE`. `QUEUE EMPTY` also
   counts as done. `take` claims: to look at the queue without claiming, use `claim.py status WAVE`.
2. Step 0, one minute: a function that needs MMI, a lane move, COP0 or VU0 code is a wall only when no shared helper of
   `include/vu0inline.h` / `include/ps2inline.h` gives the instructions (inline asm of your own is never allowed, AGENTS.md). Then say
   `SKIP need-helper <instructions>`, one line of what it computes ("4x4 matrix times vector, w ignored"; add "FPU" when the result
   depends on PS2 FPU behaviour: no denormals, infinities or NaNs), and take the next function; the lead records it in
   `config/matching/function_status.tsv`. Otherwise use the helpers and run `try.py` with `TRY_VU0=1`. Two VU0 tricks, measured
   (docs/contributing/levers.md "VU0 near misses"): a scalar quad that retail stores to the stack is a `union VU_SCALE { QW q; VECTOR v; }`
   local, and a commutative helper's operand order decides register sharing (swap it first at score 2 to 4). A `nop` that no wording
   of the C gives is not a wall by itself: the build's assembler pads short loops like retail (docs/build/assembler.md), so look for
   the real cause first.
3. A packet line `parked source` (`data/matching/cleanup-pending/` or `asm-archive/`) is a source that once scored 0: copy it to your scratch folder
   and start there. A cleanup-pending one only needs its raw `M2C_UNK`/`M2C_FIELD` offsets turned into named struct fields (or its padding local
   removed) with the score still 0; an asm-archive one needs the plain C its inline asm or register pin stood in for.
   Work in your scratch folder only. Never edit `src/`, `nonmatching/`, `config/` or `data/`. Start from the best draft; rewrite from
   retail's block structure with real types and prototypes before fiddling with statement order.
3a. **Diagnose before the second compile** (docs/contributing/matching.md "Reading the compiler's source", docs/build/recon-compiler.md). When the diff of the
   best draft is a register swap, an instruction order, a delay-slot fill or a loop form, do not search wordings. First run `.venv/bin/python scripts/matching/regalloc.py`
   (and `sched1.py` or `globalalloc.py` where the diff is an order) on the draft, name the deciding pass (allocation priority, sched1, reorg, loop), and do the
   priority arithmetic (`floor_log2(refs) * refs / live length`, from the `.lreg` dump). To test a candidate wording without spending a try, compile it with
   `EE_SN_RECON=work/ref/out/sn136` (dumps land beside the output; about 2x slower than retail's wibo). Spend a `try.py` run only on a wording the dump says
   changes refs, live length or the pass's input. The reconstruction is a lab, never the judge: only `try.py` under retail's compiler scores. A lever found from
   it is named `source:recon-compiler <file>` in your report. A diff that is a type, a field or a callee signature needs no dump.
   Your final line per function also says which pass decided the diff and where the dump is (`PASS <pass> <scratch dump path>`), or `PASS none <why no dump>`.
4. Run every attempt as the packet says: `TRY_ARM=$WAVE-$ID TRY_BUDGET=<n> python3 scripts/matching/try.py 0xADDR file`. The tool logs
   each run and refuses past the budget (`BUDGET`, exit 3): stop there. The log decides; nothing you write counts as a match. A source
   that does not compile also costs a run: check the syntax first.
5. Plain C++ only (AGENTS.md "Matching rules" and the Rulings): no volatile on ordinary data, no register pins, no inline asm at all, no dummy
   operands, no wrong prototypes. `check_source.py` flags every local that nothing uses when it is an array or a scalar, whatever its name (`int dead[2]`):
   a frame slot retail shows is a typed local the original plausibly declared (a struct), never a filler array; say so in your report when you keep one.
   Debug dumps (`-dL`) go to your scratch folder. Use the shared types of `include/` when they exist; of two wordings that both
   score 0, keep the typed one (AGENTS.md "Preservation first", the tie-break rule): a member over a cast offset, a virtual call
   over a hand-written vtable call.
6. A function that scores 0 only with `TRY_ASSEMBLER=sony29` (an SDK-range function: `sd`/`ld` saves, tail calls) is `NEAR needs sony29`: the
   lead adds its address to `config/us/sony_gcc29.txt`. Never edit that file or `config/matching/symbol_addrs.txt` yourself: either changes the scorer fingerprint and the log of every
   worker's runs stops counting (the lead edits them only after `claim.py land` has staged the wave).
7. Before you write EXACT, run `python3 scripts/matching/check_source.py <your final file>`: it must print `ok`. It checks what a matched
   source may not hold (inline asm, register pins, `volatile` on plain data, raw `M2C_UNK` offsets, m2c temp names, tabs, a padding
   local); a source that scores 0 and fails it is parked, not matched. Then re-run `try.py` on that exact file: only its `score 0`
   in the log counts.
8. Final message, after `done` printed `DONE`: one line per function, `0xADDR EXACT <scratch file>|NEAR <what still differs>|SKIP <why>`, plus the `PASS` field of step 3a.
   A function you claimed by mistake and never touched is reported as `0xADDR UNTOUCHED`.
