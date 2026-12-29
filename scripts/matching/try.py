#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""try.py <address> <source.cpp> [--symbol NAME] [--record] [--quiet] - decomp.wtf's compile_and_diff for Sly 2.

  python3 scripts/matching/try.py 0x116e30 data/matching/src/ary.cpp --record      (from the lab root)

Compiles the source with Sly 2's compiler (SN ProDG ee-gcc 2.95.3 build 1.36, -O2 -G0 -ffast-math -fno-exceptions,
through wibo) and compares the function at <address> with the binary (scripts/matching/compare.py): instructions with
relocated fields masked, then the link check (every call and %hi/%lo pair must resolve through
config/matching/symbol_addrs.txt to the address the binary has). Prints `score N` (0 = byte-identical once linked) and a
side-by-side diff (binary left, ours right). The function in the object is the one named --symbol, else the
registry's name for the address, else the only function in the object.

--record: counts the try in data/matching/functions.tsv (tries, best score; status `tried`, or `matched` with the
source path at score 0). --replace-best (with --record) sets `best` to this score even when it is higher: for a draft whose lower
score came from a wrong call (a callee given the wrong arguments), so the registry shows the honest one.

At score 0 (not --quiet) it also says what would stop the match from landing: the rule check of check_source.py (RULES; WARNING
lines are for the reader, never a ban) and, for a function inside a whole file (config/us/whole_files.tsv), a trial merge into that
file, proved and written nowhere (WHOLE FILE: `would land`, or why not: a callee or global the file declares otherwise).

Every run is also appended to work/matching/runs.log (time, TRY_ARM, address, score, sha1, kept copy under work/matching/kept/, fingerprint of the
toolchain: claim.py ignores a run made under another one);
the lead lands from that log (claim.py). TRY_ARM=<name> TRY_BUDGET=<n> in the environment limits the arm to n runs per function:
the n+1th prints BUDGET and exits 3 without compiling. The size compared is the split's (work/matching/split: spimdisasm, jump tables included).
"""
import argparse
import csv
import fcntl
import hashlib
import os
import shutil
import time
import subprocess
import sys

LAB = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
COMPILER = os.path.join(LAB, 'work', 'matching', 'compilers', 'ee-gcc2.95.3-136')
WIBO = os.path.join(LAB, 'work', 'matching', 'tools', 'wibo-macos')
PYTHON = os.path.join(LAB, 'work', 'matching', 'venv', 'bin', 'python')
FLAGS = ['-O2', '-G0', '-ffast-math', '-fno-exceptions']
REGISTRY = os.path.join(LAB, 'data', 'matching', 'functions.tsv')
SYMBOLS = os.path.join(LAB, 'config', 'matching', 'symbol_addrs.txt')
INCLUDE = os.path.join(LAB, 'data', 'matching', 'include')


def registry():
    return list(csv.DictReader(open(REGISTRY, encoding='utf-8'), delimiter='\t'))


def toolchain_fingerprint():
    """The scorer's fingerprint of what a score depends on besides the source (compiler flags, assembler, include/): runs.log and judged/
    carry it, so a result from another toolchain is never mistaken for one from this."""
    import scorer
    return scorer.fingerprint()


def note_repeat(address, source, score):
    """Remembers every source judged (not --quiet: the permuter judges thousands) in
    work/matching/judged/<ADDRESS>.tsv and says so when this exact source was judged before under the same toolchain: the same source is
    easy to resubmit by accident, but a score from another assembler or flag set says nothing about this one."""
    digest = hashlib.sha1(open(source, 'rb').read()).hexdigest()
    fingerprint = toolchain_fingerprint()
    path = os.path.join(LAB, 'work', 'matching', 'judged', f'{address:06X}.tsv')
    os.makedirs(os.path.dirname(path), exist_ok=True)
    earlier = [fields[1] for fields in (line.split('\t') for line in open(path, encoding='utf-8').read().splitlines())
               if fields[0] == digest and len(fields) > 2 and fields[2] == fingerprint] if os.path.exists(path) else []
    with open(path, 'a', encoding='utf-8') as handle:
        handle.write(f'{digest}\t{"error" if score is None else score}\t{fingerprint}\n')
    if earlier:
        return f'NOTE: this exact source was judged {len(earlier)} time(s) before (score {", ".join(earlier)}): the result will not change, change the code.'
    return ''


RUNS_LOG = os.path.join(LAB, 'work', 'matching', 'runs.log')
KEPT = os.path.join(LAB, 'work', 'matching', 'kept')


def runs_of(arm, address):
    """How many runs the log holds for this arm (TRY_ARM) and function."""
    if not os.path.exists(RUNS_LOG):
        return 0
    count = 0
    for line in open(RUNS_LOG, encoding='utf-8'):
        fields = line.rstrip('\n').split('\t')
        if len(fields) > 3 and fields[1] == arm and int(fields[2], 16) == address:
            count += 1
    return count


def log_run(arm, address, score, source, lang, quiet):
    """The tool's own record of a run (the lead lands from this, not from a worker's message): time, arm, address, score,
    sha1 and a kept copy of the source. A --quiet run without TRY_ARM (the permuter judges thousands) is logged only at score 0."""
    if quiet and not arm and score != 0:
        return
    data = open(source, 'rb').read()
    digest = hashlib.sha1(data).hexdigest()
    extension = '.c' if lang == 'c' else '.cpp'
    os.makedirs(KEPT, exist_ok=True)
    kept = os.path.join(KEPT, f'{address:06X}-{digest[:10]}{extension}')
    if not os.path.exists(kept):
        shutil.copyfile(source, kept)
    os.makedirs(os.path.dirname(RUNS_LOG), exist_ok=True)
    with open(RUNS_LOG, 'a', encoding='utf-8') as handle:
        fcntl.flock(handle, fcntl.LOCK_EX)
        handle.write(f'{int(time.time())}\t{arm}\t{address:06X}\t{"error" if score is None else score}\t{digest}\t{os.path.relpath(kept, LAB)}'
                     f'\t{toolchain_fingerprint()}\n')


def landing_report(address, name, source):
    """Lines saying whether a source that scores 0 can land: its rule check (check_source.py) and, inside a whole file, a trial merge."""
    sys.path[:0] = [os.path.join(LAB, 'scripts', 'matching'), os.path.join(LAB, 'scripts', 'build'), os.path.join(LAB, 'scripts')]
    import check_source
    import make_whole_files
    text = open(source, encoding='utf-8').read()
    found = check_source.problems(text)
    lines = [f'RULES: {kind}: line {number}: {what}' for number, kind, what in found] or ['RULES: ok']
    lines += [f'WARNING: line {number}: a local holding a global\'s address (banned if it only keeps the address in a register): {what}'
              for number, what in check_source.global_address_locals(text)]
    lines += [f'WARNING: line {number}: a literal given its own name: {what}' for number, what in check_source.literal_locals(text)]
    if make_whole_files.whole_file_of(address) is not None:
        if make_whole_files.already_landed(address, name):
            lines.append('WHOLE FILE: the function is in its whole file already')
        else:
            landed, message, _ = make_whole_files.land(address, source, write=False)
            lines.append(f'WHOLE FILE: {message}' if landed else f'WHOLE FILE: would not land: {message}')
    return lines


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('address', type=lambda text: int(text, 16))
    parser.add_argument('source')
    parser.add_argument('--symbol')
    parser.add_argument('--record', action='store_true')
    parser.add_argument('--quiet', action='store_true')
    parser.add_argument('--replace-best', action='store_true', help='with --record: set best to this score even when it is higher')
    parser.add_argument('--lang', default=None, choices=['c', 'c++'], help='source language (default: C for a .c file, C++ otherwise; Sony\'s sibling calls (`j callee`) and the SDK range need C)')
    arguments = parser.parse_args()
    arguments.lang = arguments.lang or ('c' if arguments.source.endswith('.c') else 'c++')
    rows = registry()
    row = next((row for row in rows if int(row['address'], 16) == arguments.address), None)
    if not row:
        sys.exit(f'0x{arguments.address:X} is not a function start in the split')
    arm = os.environ.get('TRY_ARM', '')
    budget = int(os.environ.get('TRY_BUDGET') or 0)
    if arm and budget and runs_of(arm, arguments.address) >= budget:
        print(f'BUDGET: {budget} runs of 0x{arguments.address:X} used by {arm}: stop, hand in the best source and say NEAR')
        return 3
    compiler = COMPILER if os.path.isdir(os.path.join(COMPILER, 'bin')) else os.path.join(COMPILER, 'cc')
    version = os.listdir(os.path.join(compiler, 'lib', 'gcc-lib', 'ee'))[0]
    build = os.path.join(LAB, 'work', 'matching', 'build', 'try')
    os.makedirs(build, exist_ok=True)
    source = os.path.abspath(arguments.source)
    obj = os.path.join(build, f'{arguments.address:06X}-{os.getpid()}.o')  # one per run: the permuter judges in parallel
    sys.path.insert(0, os.path.join(LAB, 'scripts', 'build'))
    import compile_unit
    ok, message = compile_unit.compile_object(arguments.lang, source, obj, assembler=os.environ.get('TRY_ASSEMBLER') or compile_unit.assembler_for(arguments.address), include=INCLUDE, localize=False, vu0=compile_unit.vu0_for(arguments.address), movables=compile_unit.movables_for(arguments.address), flags=compile_unit.flags_for(arguments.address))
    compile_result = subprocess.CompletedProcess([], 0 if ok else 1, '', message)
    if compile_result.returncode != 0:
        print('compile error')
        print((compile_result.stdout + compile_result.stderr).strip()[-3000:])
        score = None
    else:
        symbol = arguments.symbol or row['name']
        command = [PYTHON, os.path.join(LAB, 'scripts', 'matching', 'compare.py'), obj, hex(arguments.address),
                   '--elf', os.path.join(LAB, 'work', 'elf', 'SCUS_973.16'), '--size', row['size'], '--symbols', SYMBOLS]
        if arguments.quiet:
            command.append('--quiet')
        result = subprocess.run(command + ['--symbol', symbol], capture_output=True, text=True)
        if result.returncode != 0 and arguments.symbol is None:  # the registry's name isn't in the object: the only function
            result = subprocess.run(command, capture_output=True, text=True)
        output = (result.stdout + result.stderr).strip()
        print(output)
        if not arguments.quiet:  # the last full diff, read by scripts/matching/classify_diffs.py
            diffs = os.path.join(LAB, 'work', 'matching', 'diffs')
            os.makedirs(diffs, exist_ok=True)
            open(os.path.join(diffs, f'{arguments.address:06X}.txt'), 'w', encoding='utf-8').write(output + '\n')
        score = int(output.split()[1]) if output.startswith('score ') else None
    if os.path.exists(obj):
        os.remove(obj)
    if score == 0 and not arguments.quiet:
        for line in landing_report(arguments.address, row['name'], source):
            print(line)
    log_run(arm or '-', arguments.address, score, source, arguments.lang, arguments.quiet)
    if not arguments.quiet:
        repeated = note_repeat(arguments.address, source, score)
        if repeated:
            print(repeated)
    if arguments.record:
        row['tries'] = str(int(row['tries'] or 0) + 1)
        if score is not None and (row['best'] == '' or score < int(row['best']) or arguments.replace_best):
            row['best'] = str(score)
        if row['status'] != 'matched':
            row['status'] = 'matched' if score == 0 else 'tried'
        if score == 0:
            row['source'] = os.path.relpath(source, LAB)
        with open(REGISTRY, 'w', encoding='utf-8', newline='') as out:
            writer = csv.DictWriter(out, list(rows[0].keys()), delimiter='\t', lineterminator='\n')
            writer.writeheader()
            writer.writerows(rows)
    return 0 if score == 0 else 1


if __name__ == '__main__':
    sys.exit(main())
