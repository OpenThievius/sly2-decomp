#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""export_nonmatching.py [--sweep results.json] [--jobs N]: publishes, for every function that is not matched yet, the best source that
compiles with the original compiler, to nonmatching/<module>/<function>.<c|cpp> and nonmatching/MANIFEST.tsv (address, name, size, file, score).

Candidates: a hand-written draft in data/matching/src/fn/<ADDRESS>.cpp or .c (the SDK range included, scored with its own
compiler through try.py) and the best m2c draft the sweep found (work/matching/sweep/results.json).
A candidate that holds a construct AGENTS.md bans (scripts/matching/record.py `scan`: volatile on ordinary data, register pins, an empty asm,
mfc1 asm) is left out, so a published score never leans on a trick. Each is scored with scripts/matching/try.py (instructions that differ
from the retail function; 0 would be a match) and the lowest score wins, a hand-written draft on a tie. Sources that do not compile are left
out. The registry (data/matching/functions.tsv) gets that score as `best` for every unmatched function with a published source, so an
honest rewrite of an inflated draft lowers or raises it to the truth. The files are never part of the image: they only give
objdiff something to compare (`make objdiff`), so the progress report counts partial work. Run from the repository root after
`make elf`; needs the compiler (see docs/build/compiler-identification.md) and your executable."""
import argparse
import concurrent.futures
import csv
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from progress import Progress  # noqa: E402
from record import scan  # noqa: E402  (what AGENTS.md bans because it only steers the compiler)
from export_src import write_tree  # noqa: E402
import scorer  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
OUTPUT = 'nonmatching'


def choose(candidates):
    """The (score, path, language) with the lowest score; the first wins a tie (so list a hand-written draft first)."""
    scored = [candidate for candidate in candidates if candidate[0] is not None]
    return min(scored, key=lambda candidate: candidate[0]) if scored else None


def directory_name(module):
    return re.sub(r'[^A-Za-z0-9_-]+', '-', module).strip('-') or 'unsorted'


def file_name(name):
    name = 'fun_' + name[len('func_'):].lower() if name.startswith('func_') else name
    return re.sub(r'[^A-Za-z0-9_]', '_', name)


def score(address, path, language):
    """The score of the source as try.py prints it, from scorer.judge in this process: a source it judged before (same toolchain, same text) is
    answered from work/matching/cache without a compile. Starting one try.py process per candidate took two minutes on an unchanged tree."""
    with open(path, encoding='utf-8') as handle:
        return scorer.judge(address, handle.read(), language)


TRACKER = []  # the Progress of main(), for the worker threads


def evaluate(job):
    address, candidates = job
    tracker = TRACKER[0] if TRACKER else None
    if tracker:
        tracker.begin(f'{address:06X}')
    best = choose([(score(address, path, language), path, language) for path, language in candidates])
    if tracker:
        tracker.tick(f'{address:06X}: {best[0] if best else None}', f'{address:06X}')
    return address, best


def published_regressions(previous, current):
    """The published near misses that got worse or lost their source: [(address, name, old score, new score or None)], by address.
    `previous` is {address: (name, score)} of the MANIFEST before this run, `current` is {address: score} of this run. A hand-written draft in
    data/matching/src/fn that stops compiling (a header change that clashes with its local type) drops out of the candidates silently, and the
    function falls back to a worse m2c draft or to none: this names it, so the draft is repaired in the registry instead of lost."""
    regressions = []
    for address, (name, old) in previous.items():
        new = current.get(address)
        if new is None or new > old:
            regressions.append((address, name, old, new))
    return sorted(regressions, key=lambda entry: int(entry[0], 16))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--sweep', default=os.path.join('work', 'matching', 'sweep', 'results.json'))
    parser.add_argument('--jobs', type=int, default=8)
    arguments = parser.parse_args()
    os.chdir(ROOT)
    report = json.load(open(os.path.join('work', 'report.json')))
    swept = {address: (path, 'c' if path.endswith('.c') else 'c++') for address, _, _, path in json.load(open(arguments.sweep)) if path}
    jobs, functions, banned_dropped = [], {}, []
    published_sources = {}
    previous_rows = os.path.join(OUTPUT, 'MANIFEST.tsv')
    if os.path.exists(previous_rows):
        for line in open(previous_rows, encoding='utf-8').read().split('\n')[1:]:
            columns = line.split('\t')
            if len(columns) > 4 and os.path.exists(os.path.join(OUTPUT, columns[3])):
                published_sources[int(columns[0], 16)] = (os.path.join(OUTPUT, columns[3]), 'c' if columns[3].endswith('.c') else 'c++')
    fragments = {int(row['address'], 16) for row in csv.DictReader(open(os.path.join('data', 'matching', 'functions.tsv'), encoding='utf-8'), delimiter='\t')
                 if row['status'] == 'fragment'}  # words between two functions: no source to publish for them
    for function in report['functions']:
        address = int(function['address'], 16)
        if function['status'] == 'c' or address in fragments:
            continue
        functions[address] = function
        candidates = []
        hand = [(os.path.join('data', 'matching', 'src', 'fn', f'{address:06X}{extension}'), language)
                for extension, language in (('.cpp', 'c++'), ('.c', 'c'))]
        published = published_sources.get(address)  # a source that lives only in nonmatching/ (no hand draft): keep it, never delete it
        for candidate in [entry for entry in hand if os.path.exists(entry[0])] + ([swept[address]] if address in swept else []) + ([published] if published else []):
            if scan(open(candidate[0], encoding='utf-8').read()):
                banned_dropped.append(address)
            else:
                candidates.append(candidate)
        if candidates:
            jobs.append((address, candidates))
    scorer.registry()
    progress = Progress(len(jobs), 'nonmatching')
    TRACKER.append(progress)
    results = []
    with concurrent.futures.ThreadPoolExecutor(arguments.jobs) as pool:
        for address, best in pool.map(evaluate, jobs):
            if best:
                results.append((address, best))
    progress.done()
    readme = open(os.path.join(OUTPUT, 'README.md')).read() if os.path.exists(os.path.join(OUTPUT, 'README.md')) else None  # documentation, not generated
    # Write only what changed: an unchanged source keeps its mtime, so ninja recompiles only the sources that changed (removing nonmatching/ and
    # copying everything again made all 784 objects stale on each `make land`)
    desired, manifest = {}, []
    with open(os.path.join('config', 'us', 'blockers.tsv'), encoding='utf-8') as handle:  # memmove is cut at memset there, not in the report's units
        blocker_sizes = {int(line.split('\t')[0], 16): int(line.split('\t')[2]) for line in handle.read().split('\n')[1:] if line}
    for address, (points, path, language) in results:
        function = functions[address]
        folder = directory_name(function['module'])
        extension = '.c' if language == 'c' else '.cpp'
        relative = os.path.join(folder, file_name(function['name']) + extension)
        if relative in desired:
            relative = os.path.join(folder, f"{file_name(function['name'])}_{address:X}{extension}")
        with open(path, 'rb') as handle:
            desired[relative] = handle.read()
        manifest.append((f'{address:#X}', function['name'], str(blocker_sizes.get(address, function['size'])), relative, str(points)))
    previous_manifest = {}
    previous_path = os.path.join(OUTPUT, 'MANIFEST.tsv')
    if os.path.exists(previous_path):
        for line in open(previous_path, encoding='utf-8').read().split('\n')[1:]:
            columns = line.split('\t')
            if len(columns) > 4 and columns[4].isdigit():
                previous_manifest[columns[0]] = (columns[1], int(columns[4]))
    for address, name, old_score, new_score in published_regressions(previous_manifest, {entry[0]: int(entry[4]) for entry in manifest}):
        print(f'WARNING: {address} {name} was published at {old_score} and is now {"gone" if new_score is None else new_score}: '
              f'does data/matching/src/fn/{int(address, 16):06X} still compile (a header it clashes with)?')
    desired['MANIFEST.tsv'] = ('address\tname\tsize\tfile\tscore\n' + ''.join('\t'.join(entry) + '\n' for entry in sorted(manifest))).encode()
    if readme is not None:
        desired['README.md'] = readme.encode()
    write_tree(OUTPUT, desired)
    registry_path = os.path.join('data', 'matching', 'functions.tsv')
    if os.path.exists(registry_path):
        rows = list(csv.DictReader(open(registry_path, encoding='utf-8'), delimiter='\t'))
        honest = {address: points for address, (points, _, _) in results}
        changed = 0
        for row in rows:
            address = int(row['address'], 16)
            if address in honest and row['status'] in ('tried', 'todo') and row['best'] != str(honest[address]):
                row['best'] = str(honest[address])
                changed += 1
        with open(registry_path, 'w', encoding='utf-8', newline='') as out:
            writer = csv.DictWriter(out, list(rows[0].keys()), delimiter='\t', lineterminator='\n')
            writer.writeheader()
            writer.writerows(rows)
        print(f'registry: best set from the published source for {changed} functions')
    print(f'{len(banned_dropped)} candidates left out for a banned construct')
    print(f'{len(manifest)} of {len(functions)} unmatched functions have a source that compiles -> {OUTPUT}/')


if __name__ == '__main__':
    main()
