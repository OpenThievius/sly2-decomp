#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""flag_sweep.py [--jobs N] [--controls N] [--out FILE] - scores every unmatched source, and a sample of matched ones, under other compiler flags.

  python3 scripts/matching/flag_sweep.py      (from the repository root)

Retail may have been built with other flags in some source files. Each source of a function that is `tried` (and a random sample of
`matched` ones, as a control that a variant is not just noise) is judged by scripts/matching/try.py under the base flags and under each
variant of VARIANTS (compile_unit.py reads COMPILE_FLAGS). One row per (function, variant) goes to the output file
(work/matching/flagsweep.tsv: address, module, status, variant, score); rows already there are skipped, so a run can be resumed. Then
scripts/matching/flag_report.py groups the rows by module."""
import argparse
import concurrent.futures
import csv
import json
import os
import random
import re
import subprocess

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
BASE = ['-O2', '-G0', '-ffast-math', '-fno-exceptions']
VARIANTS = {
    'base': BASE,
    'O1': ['-O1', '-G0', '-ffast-math', '-fno-exceptions'],
    'O3': ['-O3', '-G0', '-ffast-math', '-fno-exceptions'],
    'G8': ['-O2', '-G8', '-ffast-math', '-fno-exceptions'],
    'G4': ['-O2', '-G4', '-ffast-math', '-fno-exceptions'],
    'no-fast-math': ['-O2', '-G0', '-fno-exceptions'],
    'exceptions': ['-O2', '-G0', '-ffast-math'],
    'no-gcse': BASE + ['-fno-gcse'],
    'no-sched1': BASE + ['-fno-schedule-insns'],
    'no-sched2': BASE + ['-fno-schedule-insns2'],
    'no-strength': BASE + ['-fno-strength-reduce'],
    'no-cse-jumps': BASE + ['-fno-cse-follow-jumps'],
    'no-rerun-cse': BASE + ['-fno-rerun-cse-after-loop'],
    'no-delayed': BASE + ['-fno-delayed-branch'],
    'no-peephole': BASE + ['-fno-peephole'],
    'no-inline': BASE + ['-fno-inline'],
    'frame-pointer': BASE + ['-fno-omit-frame-pointer'],
    # loop.c's hoisting threshold is 1 + the registers the allocator may use, and the vu0 flag family changes that count (docs/toolchain/loops.md)
    'vf7': BASE + ['-mvu0-use-vf0-7'],
    'vf15': BASE + ['-mvu0-use-vf0-15'],
    'vf16': BASE + ['-mvu0-use-vf0-16'],
    'vf30': BASE + ['-mvu0-use-vf0-30'],
    'vf31': BASE + ['-mvu0-use-vf0-31'],
    # the spelling sly1-decomp's notes use: measured 2026-11-14, vf30 and vf31 act like the numeric forms, vf1, vf5 and vf15 do nothing
    'vfv30': BASE + ['-mvu0-use-vf0-vf30'],
    'vfv31': BASE + ['-mvu0-use-vf0-vf31'],
    'movables': BASE + ['-fmove-all-movables'],
    # rac3-decomp (docs/contributing/LESSONS.md): loop tail-block insns sitting in earlier blocks point at sched1's interblock motion; unsplit
    # addresses and strict aliasing are the other per-file cuts that project uses
    'no-interblock': BASE + ['-fno-sched-interblock'],
    'no-split-addresses': BASE + ['-mno-split-addresses'],
    'no-strict-aliasing': BASE + ['-fno-strict-aliasing'],
    'no-sched-spec': BASE + ['-fno-sched-spec'],
    # every other option SN's cc1 accepts that no earlier sweep tried (probed 2026-12-15: an option cc1 rejects prints `Invalid option`)
    'no-defer-pop': BASE + ['-fno-defer-pop'],
    'force-mem': BASE + ['-fforce-mem'],
    'force-addr': BASE + ['-fforce-addr'],
    'no-function-cse': BASE + ['-fno-function-cse'],
    'no-thread-jumps': BASE + ['-fno-thread-jumps'],
    'no-cse-skip-blocks': BASE + ['-fno-cse-skip-blocks'],
    'no-expensive': BASE + ['-fno-expensive-optimizations'],
    'no-caller-saves': BASE + ['-fno-caller-saves'],
    'caller-saves': BASE + ['-fcaller-saves'],
    'no-regmove': BASE + ['-fno-regmove'],
    'no-optimize-register-move': BASE + ['-fno-optimize-register-move'],
    'no-rerun-loop-opt': BASE + ['-fno-rerun-loop-opt'],
    'unroll-loops': BASE + ['-funroll-loops'],
    'sched-spec-load': BASE + ['-fsched-spec-load'],
    'strict-aliasing': BASE + ['-fstrict-aliasing'],
    'no-branch-count-reg': BASE + ['-fno-branch-count-reg'],
    'no-inline-functions': BASE + ['-fno-inline-functions'],
    'inline-functions': BASE + ['-finline-functions'],
    'no-gpopt': BASE + ['-mno-gpopt'],
    'gpopt': BASE + ['-mgpopt'],
    'split-addresses': BASE + ['-msplit-addresses'],
    'memcpy': BASE + ['-mmemcpy'],
    'check-zero-division': BASE + ['-mcheck-zero-division'],
    'long-calls': BASE + ['-mlong-calls'],
    'embedded-data': BASE + ['-membedded-data'],
    'long64': BASE + ['-mlong64'],
    'int64': BASE + ['-mint64'],
    'vfn3': BASE + ['-mvu0-use-vf0-vf3'],
    'vfn7': BASE + ['-mvu0-use-vf0-vf7'],
    'vfn11': BASE + ['-mvu0-use-vf0-vf11'],
    'vfn19': BASE + ['-mvu0-use-vf0-vf19'],
    'vfn23': BASE + ['-mvu0-use-vf0-vf23'],
    'vfn27': BASE + ['-mvu0-use-vf0-vf27'],
}


def source_of(address, row):
    if row['status'] == 'matched' and row['source']:
        return row['source']
    for pattern in ('data/matching/src/fn/%06X.cpp', 'data/matching/src/auto/%06X.c', 'data/matching/src/twin/%06X.cpp'):
        if os.path.exists(os.path.join(ROOT, pattern % address)):
            return pattern % address
    return None


def judge(job):
    address, source, variant = job
    environment = dict(os.environ, COMPILE_FLAGS=' '.join(VARIANTS[variant]))
    result = subprocess.run(['python3', 'scripts/matching/try.py', hex(address), source, '--lang', 'c' if source.endswith('.c') else 'c++', '--quiet'],
                            capture_output=True, text=True, cwd=ROOT, env=environment)
    match = re.match(r'score (\d+)', result.stdout)
    return address, variant, int(match.group(1)) if match else None


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--jobs', type=int, default=12)
    parser.add_argument('--controls', type=int, default=300)
    parser.add_argument('--variants', help='comma-separated names of VARIANTS to run (default all)')
    parser.add_argument('--out', default=os.path.join(ROOT, 'work', 'matching', 'flagsweep.tsv'))
    arguments = parser.parse_args()
    rows = {int(row['address'], 16): row for row in csv.DictReader(open(os.path.join(ROOT, 'data', 'matching', 'functions.tsv')), delimiter='\t')}
    modules = {int(function['address'], 16): function['module'] for function in json.load(open(os.path.join(ROOT, 'work', 'report.json')))['functions']}
    tried = sorted(address for address, row in rows.items() if row['status'] == 'tried' and source_of(address, row))
    matched = sorted(address for address, row in rows.items() if row['status'] == 'matched' and source_of(address, row))
    random.Random(1).shuffle(matched)
    chosen = [(address, 'tried') for address in tried] + [(address, 'matched') for address in matched[:arguments.controls]]
    done = set()
    if os.path.exists(arguments.out):
        done = {(int(line.split('\t')[0], 16), line.split('\t')[3]) for line in open(arguments.out) if line.strip()}
    jobs = [(address, source_of(address, rows[address]), variant) for address, status in chosen for variant in (arguments.variants.split(',') if arguments.variants else VARIANTS) if (address, variant) not in done]
    status_of = dict(chosen)
    os.makedirs(os.path.dirname(arguments.out), exist_ok=True)
    with open(arguments.out, 'a') as out, concurrent.futures.ThreadPoolExecutor(arguments.jobs) as pool:
        for address, variant, score in pool.map(judge, jobs):
            out.write(f'0x{address:X}\t{modules.get(address, "")}\t{status_of[address]}\t{variant}\t{"" if score is None else score}\n')
            out.flush()
    print(f'{len(jobs)} compiles for {len(chosen)} functions')


if __name__ == '__main__':
    main()
