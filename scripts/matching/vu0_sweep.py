#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""vu0_sweep.py [--list FILE] [--values 9,10,...] [--jobs N] [--out FILE] - scores the VU0 functions under other `-mvu0-use-vf0-vfN` options.

  .venv/bin/python scripts/matching/vu0_sweep.py --list work/matching/vu0-matched.txt --values 9,12,15,18,21,24,27

`scripts/build/compile_unit.py` compiles a function with `-mvu0-use-vf0-15` (VU0_FLAG) when its source includes vu0inline.h or its address is in
config/us/vu0_regs.txt. The flag bounds how many VU registers the allocator may use, which also moves loop.c's hoisting threshold
(`1 + the number of non-fixed registers`, docs/toolchain/loops.md), so a function that hoists one constant more or fewer than retail may
need another N. A wave worker on 0x19B110 (2026-12-15) saw `-mvu0-use-vf0-vf24` change the function (61 to 39). SN's parser reads N only in the
`vfN` spelling. This patches VU0_FLAG in process, so config and compile_unit.py stay as they are, and writes one row per (function, N):
address, status, value, score (`base` is the flag the build uses). Run it on matched functions first: a value that breaks matched
functions is not retail's, and one that breaks none and improves unmatched ones is a lead (a per-function row in config/us/function_flags.tsv
or a new flag line, measured on a second function before it counts)."""
import argparse
import concurrent.futures
import csv
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'build'))
import compile_unit  # noqa: E402
import flag_sweep  # noqa: E402
import scorer  # noqa: E402

ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
BASE_FLAG = compile_unit.VU0_FLAG


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--list', required=True, help='file of hex addresses, one per line')
    parser.add_argument('--values', default='9,12,15,18,21,24,27')
    parser.add_argument('--jobs', type=int, default=6)
    parser.add_argument('--out', default=os.path.join(ROOT, 'work', 'matching', 'vu0sweep.tsv'))
    arguments = parser.parse_args()
    rows = {int(row['address'], 16): row for row in csv.DictReader(open(os.path.join(ROOT, 'data', 'matching', 'functions.tsv')), delimiter='\t')}
    addresses = [int(line, 16) for line in open(arguments.list).read().split() if line.strip()]
    done = set()
    if os.path.exists(arguments.out):
        done = {(int(line.split('\t')[0], 16), line.split('\t')[2]) for line in open(arguments.out) if line.strip()}
    for value in ['base'] + arguments.values.split(','):
        compile_unit.VU0_FLAG = BASE_FLAG if value == 'base' else f'-mvu0-use-vf0-vf{value}'
        jobs = [address for address in addresses if (address, value) not in done and flag_sweep.source_of(address, rows[address])]

        def run(address):
            path = flag_sweep.source_of(address, rows[address])
            text = open(os.path.join(ROOT, path), errors='replace').read()
            return address, scorer.judge(address, text + f'\n// vu0sweep {value}\n', 'c' if path.endswith('.c') else 'c++')

        with open(arguments.out, 'a') as out, concurrent.futures.ThreadPoolExecutor(arguments.jobs) as pool:
            for address, score in pool.map(run, jobs):
                out.write(f'0x{address:X}\t{rows[address]["status"]}\t{value}\t{"" if score is None else score}\n')
                out.flush()
        print(f'{value}: {len(jobs)} compiles', flush=True)


if __name__ == '__main__':
    main()
