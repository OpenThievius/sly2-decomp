#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""history.py update|compact|show ADDRESS|summary - the distilled run history of every function (data/matching/history.tsv).

  .venv/bin/python scripts/matching/history.py update        fold the new lines of work/matching/runs.log into history.tsv
  .venv/bin/python scripts/matching/history.py compact       update, gzip the raw log to work/matching/archive/, keep the lines that matter
  .venv/bin/python scripts/matching/history.py show 0x1B6CC0 what the history says of one function
  .venv/bin/python scripts/matching/history.py summary       how many functions the history calls exhausted
  .venv/bin/python scripts/matching/history.py replay [--sweep] [ARCHIVE]   the rule over the archived history of the matched functions: its false positives

work/matching/runs.log is one line per try.py run (time, arm, address, score, sha1, kept copy, toolchain fingerprint) and grows without bound
(1 million lines by 2026-12-01, mostly the same source re-judged). history.tsv keeps what a decision needs, one row per function: tries, arms, first and last time, the best score and the run that reached it, the tries since, and how many runs scored 0.
A score of 0 in the log is not a match (a masked compare, a source that fails the link check or the rules): `make elf` decides.

`update` is incremental: history.meta holds the byte offset it has read up to, so a line is counted once. `compact` runs `update`, archives the
whole log, then rewrites runs.log with only the lines that something still reads:
  * every line of an arm that belongs to a wave in work/matching/waves, made under the current toolchain fingerprint (claim.py status, verify and
    land read exactly those);
  * the run that first reached each new best score of a function, and the first source that scored 0 (again for each distinct source made
    under the current toolchain);
  * the last line of each (arm, function) made under the current toolchain.
claim.py and try.py read the compacted log unchanged (same columns). Do not compact while workers run: a live arm's budget (TRY_BUDGET) counts its lines.

`best` in a row is the lowest score any run ever logged, under any toolchain, including drafts later banned or rejudged: it is information, never a
decision. Progress is measured two ways that survive a toolchain change:
  * `epoch_best` is the lowest score under the toolchain fingerprint the function was last run with; a run that beats it, or the first run under
    a new fingerprint (the registry's best is rejudged after a toolchain change, so a new toolchain is a new start), is progress;
  * `floor` is the registry's best (data/matching/functions.tsv) when `update` last looked; `update` counts it as progress when it got lower
    (a near miss recorded with try.py --record, or a landing).
`since_progress` counts the runs since the last progress; a run that beats `floor` is progress too. Re-judging a draft is not progress.

`exhausted(address)` is the effort test the queue tools use (claim.py init): the function is still open (registry status `tried` or `todo`) with a
best above 0, and the rule held at some point (at least MIN_TRIES runs over MIN_ARMS arms and at least STAGNANT runs since the last progress)
and nothing has cleared it since: the flag latches, because a toolchain change restarts the progress count and must not lift a wall (a measured lever
of levers.tsv does that), and only a lower registry best or a run below it clears it. The thresholds are applied as runs are folded in, so changing
them means `rebuild`. The defaults are measured:
`replay` runs the rule over the archived history of every matched function, and at 100 runs over 3 arms with 75 since progress it would have blocked
2 of 5,830 before their first 0 while flagging 75 open functions (20 / 3 / 15 blocked 227 to 277 of them). It measures effort, not proof: the
function_status.tsv row says what would unlock a retry, and a named finding always overrides it."""
import argparse
import collections
import csv
import gzip
import os
import shutil
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
RUNS_LOG = os.path.join(ROOT, 'work', 'matching', 'runs.log')
ARCHIVE = os.path.join(ROOT, 'work', 'matching', 'archive')
WAVES = os.path.join(ROOT, 'work', 'matching', 'waves')
HISTORY = os.path.join(ROOT, 'data', 'matching', 'history.tsv')
META = os.path.join(ROOT, 'data', 'matching', 'history.meta')
FUNCTIONS = os.path.join(ROOT, 'data', 'matching', 'functions.tsv')
FIELDS = ['address', 'tries', 'arms', 'first_time', 'last_time', 'best', 'best_time', 'best_kept', 'best_fingerprint', 'since_progress', 'epoch_fingerprint',
          'epoch_best', 'floor', 'exhausted', 'zeros']
MIN_TRIES, MIN_ARMS, STAGNANT = 100, 3, 75
NO_FINGERPRINT = '-'


def configure(root):
    """Points the module at another repository root (the tests build a temporary one)."""
    global ROOT, RUNS_LOG, ARCHIVE, WAVES, HISTORY, META, FUNCTIONS
    ROOT = root
    RUNS_LOG = os.path.join(root, 'work', 'matching', 'runs.log')
    ARCHIVE = os.path.join(root, 'work', 'matching', 'archive')
    WAVES = os.path.join(root, 'work', 'matching', 'waves')
    HISTORY = os.path.join(root, 'data', 'matching', 'history.tsv')
    META = os.path.join(root, 'data', 'matching', 'history.meta')
    FUNCTIONS = os.path.join(root, 'data', 'matching', 'functions.tsv')


def parse(line):
    """(time, arm, address, score or None, sha1, kept, fingerprint) of one runs.log line; None when it is not one."""
    fields = line.rstrip('\n').split('\t')
    if len(fields) < 6:
        return None
    try:
        when, address = int(fields[0]), int(fields[2], 16)
    except ValueError:
        return None
    score = int(fields[3]) if fields[3].lstrip('-').isdigit() else None
    return when, fields[1], address, score, fields[4], fields[5], fields[6] if len(fields) > 6 and fields[6] else NO_FINGERPRINT


def arm_family(arm):
    """The campaign an arm belongs to: `S5a-k01` and `S5a-k02` are one, a bare `-` (no TRY_ARM) or `tsearch` is its own."""
    return arm.split('-')[0] if '-' in arm[1:] else arm


def registry_best():
    """{address: best score} of the open functions (registry status `tried` or `todo`, best above 0) in data/matching/functions.tsv: the honest
    floors of the exhaustion test. Matched functions and ones with no score have none; {} without a registry."""
    floors = {}
    if os.path.exists(FUNCTIONS):
        with open(FUNCTIONS, encoding='utf-8') as handle:
            for row in csv.DictReader(handle, delimiter='\t'):
                if row['status'] in ('tried', 'todo') and row['best'].isdigit() and int(row['best']) > 0:
                    floors[int(row['address'], 16)] = int(row['best'])
    return floors


def read_rows():
    """{address: row} from history.tsv; arms is a comma-joined set of families."""
    rows = {}
    if os.path.exists(HISTORY):
        with open(HISTORY, encoding='utf-8') as handle:
            for row in csv.DictReader(handle, delimiter='\t'):
                rows[int(row['address'], 16)] = row
    return rows


def write_rows(rows):
    os.makedirs(os.path.dirname(HISTORY), exist_ok=True)
    with open(HISTORY + '.tmp', 'w', encoding='utf-8', newline='') as handle:
        writer = csv.DictWriter(handle, fieldnames=FIELDS, delimiter='\t', lineterminator='\n')
        writer.writeheader()
        for key in sorted(rows):
            writer.writerow(rows[key])
    os.replace(HISTORY + '.tmp', HISTORY)


def read_offset():
    try:
        with open(META, encoding='utf-8') as handle:
            return int(handle.read().split()[0])
    except (OSError, ValueError, IndexError):
        return 0


def write_offset(offset):
    os.makedirs(os.path.dirname(META), exist_ok=True)
    with open(META, 'w', encoding='utf-8') as handle:
        handle.write(f'{offset}\n')


def holds(tries, arms, since, min_tries=None, min_arms=None, stagnant=None):
    """True when a function with this many runs over this many arms, `since` runs after its last progress, has been tried enough."""
    return (tries >= (MIN_TRIES if min_tries is None else min_tries) and arms >= (MIN_ARMS if min_arms is None else min_arms)
            and since >= (STAGNANT if stagnant is None else stagnant))


def advance(epoch_fingerprint, epoch_best, since, run):
    """(epoch fingerprint, epoch best or None, runs since progress) after one run. The first run under a new fingerprint, or a score below the epoch's
    lowest, is progress (since goes to 0); anything else adds one."""
    score, fingerprint = run[3], run[6]
    if fingerprint != epoch_fingerprint:
        return fingerprint, score, 0
    if score is not None and (epoch_best is None or score < epoch_best):
        return fingerprint, score, 0
    return epoch_fingerprint, epoch_best, since + 1


def fold(rows, run):
    """Adds one parsed run to the rows (apply_floors resets since_progress when the registry's best has improved)."""
    when, arm, address, score, digest, kept, fingerprint = run
    row = rows.get(address)
    if row is None:
        row = rows[address] = {'address': f'0x{address:06X}', 'tries': '0', 'arms': '', 'first_time': str(when), 'last_time': str(when), 'best': '',
                               'best_time': '', 'best_kept': '', 'best_fingerprint': '', 'since_progress': '0', 'epoch_fingerprint': '', 'epoch_best': '',
                               'floor': '', 'exhausted': '0', 'zeros': '0'}
    row['tries'] = str(int(row['tries']) + 1)
    arms = set(filter(None, row['arms'].split(',')))
    arms.add(arm_family(arm))
    row['arms'] = ','.join(sorted(arms))
    row['last_time'] = str(max(when, int(row['last_time'])))
    row['first_time'] = str(min(when, int(row['first_time'])))
    epoch_fingerprint, epoch_best, since = advance(row['epoch_fingerprint'], int(row['epoch_best']) if row['epoch_best'] != '' else None,
                                                   int(row['since_progress']), run)
    if row['floor'] != '' and score is not None and score < int(row['floor']):  # a draft better than the registry's best: progress, even before it is recorded
        since, row['exhausted'] = 0, '0'
    row.update(epoch_fingerprint=epoch_fingerprint, epoch_best='' if epoch_best is None else str(epoch_best), since_progress=str(since))
    if row['exhausted'] == '0' and holds(int(row['tries']), len(arms), since):
        row['exhausted'] = '1'
    if score == 0:
        row['zeros'] = str(int(row['zeros']) + 1)
    if score is not None and (row['best'] == '' or score < int(row['best'])):
        row.update(best=str(score), best_time=str(when), best_kept=kept, best_fingerprint=fingerprint)


def apply_floors(rows, floors):
    """Notes the registry's best of each open function in its row, and resets since_progress when it is lower than the one noted before."""
    for address, row in rows.items():
        now = floors.get(address)
        if now is None:
            row['floor'] = ''
        else:
            if row['floor'] != '' and now < int(row['floor']):
                row['since_progress'], row['exhausted'] = '0', '0'
            row['floor'] = str(now)


def update():
    """Folds the lines of runs.log after the stored offset into history.tsv; returns how many."""
    if not os.path.exists(RUNS_LOG):
        return 0
    size = os.path.getsize(RUNS_LOG)
    offset = read_offset()
    if size < offset:
        raise SystemExit(f'runs.log is shorter than the offset history.meta holds ({size} < {offset}): it was rewritten without `history.py compact`. '
                         'Rebuild: delete data/matching/history.tsv and history.meta, run `update` on the archived log, then `compact`.')
    rows = read_rows()
    count = 0
    with open(RUNS_LOG, 'rb') as handle:
        handle.seek(offset)
        for raw in handle:
            if not raw.endswith(b'\n'):  # a line still being written
                break
            offset += len(raw)
            run = parse(raw.decode('utf-8', 'replace'))
            if run:
                fold(rows, run)
                count += 1
    apply_floors(rows, registry_best())
    write_rows(rows)
    write_offset(offset)
    return count


def rebuild(archive):
    """Rebuilds history.tsv from a gzipped full log (the archive `compact` wrote) plus the lines of runs.log newer than it, with the floors of the
    registry as it is now. Use it after the meaning of a row changes. Returns the number of lines folded."""
    rows, count, newest = {}, 0, 0
    with gzip.open(archive, 'rt', encoding='utf-8') as handle:
        for line in handle:
            run = parse(line)
            if run:
                fold(rows, run)
                newest = max(newest, run[0])
                count += 1
    if os.path.exists(RUNS_LOG):
        with open(RUNS_LOG, 'rb') as handle:
            for raw in handle:
                run = parse(raw.decode('utf-8', 'replace')) if raw.endswith(b'\n') else None
                if run and run[0] > newest:
                    fold(rows, run)
                    count += 1
        write_offset(os.path.getsize(RUNS_LOG))
    apply_floors(rows, registry_best())
    write_rows(rows)
    return count


def replay(archive, thresholds):
    """[(tries, arms, stagnant, matched blocked, matched with a first 0, open flagged, open functions)] for each threshold triple: the exhaustion rule
    run over the archived log. For each matched function it asks whether the rule would have held before the function's first run that scored 0
    (a false positive: the function matched anyway), and for each open non-blocker function whether it holds at any point."""
    sys.path.insert(0, HERE)
    import status
    registry = {}
    with open(FUNCTIONS, encoding='utf-8') as handle:
        for row in csv.DictReader(handle, delimiter='\t'):
            registry[int(row['address'], 16)] = row['status']
    permanent = status.blockers()
    runs = collections.defaultdict(list)
    with gzip.open(archive, 'rt', encoding='utf-8') as handle:
        for line in handle:
            run = parse(line)
            if run:
                runs[run[2]].append(run)
    matched, still_open = {}, {}
    for address, sequence in runs.items():
        sequence.sort(key=lambda run: run[0])
        if registry.get(address) == 'matched':
            zero = next((index for index, run in enumerate(sequence) if run[3] == 0), None)
            if zero is not None:
                matched[address] = sequence[:zero]
        elif registry.get(address) in ('tried', 'todo') and address not in permanent:
            still_open[address] = sequence

    def held(sequence, tries, arms, stagnant):
        seen, epoch_fingerprint, epoch_best, since = set(), '', None, 0
        for count, run in enumerate(sequence, 1):
            seen.add(arm_family(run[1]))
            epoch_fingerprint, epoch_best, since = advance(epoch_fingerprint, epoch_best, since, run)
            if holds(count, len(seen), since, tries, arms, stagnant):
                return True
        return False
    return [(tries, arms, stagnant, sum(held(sequence, tries, arms, stagnant) for sequence in matched.values()), len(matched),
             sum(held(sequence, tries, arms, stagnant) for sequence in still_open.values()), len(still_open))
            for tries, arms, stagnant in thresholds]


SWEEP = ((20, 3, 15), (50, 3, 40), (100, 3, 75), (100, 4, 75), (200, 3, 150))


def wave_prefixes():
    return tuple(name + '-' for name in os.listdir(WAVES)) if os.path.isdir(WAVES) else ()


def keep_lines(lines, prefixes, current):
    """The indexes of the lines of `lines` (parsed runs, or None) that compaction keeps. A wave's lines count only under `current`, the
    fingerprint of the toolchain now (claim.py ignores the others), so only those are kept whole. Otherwise: each new best score of a function
    (its first source at that score), the first source of a function that scored 0, once per toolchain, and the last line of each (arm, function)
    made under `current`."""
    keep = set()
    last_of_arm = {}
    for index, run in enumerate(lines):
        if run and run[6] == current:
            last_of_arm[(run[1], run[2])] = index
    keep.update(last_of_arm.values())
    best = {}
    zero_seen = set()
    for index, run in enumerate(lines):
        if not run:
            continue
        when, arm, address, score, digest, kept, fingerprint = run
        improves = score is not None and (address not in best or score < best[address])
        if improves:
            best[address] = score
            keep.add(index)
        if prefixes and fingerprint == current and arm.startswith(prefixes):
            keep.add(index)
            continue
        if score == 0 and (address, digest) not in zero_seen and (fingerprint == current or (address, None) not in zero_seen):
            zero_seen.add((address, digest))
            zero_seen.add((address, None))
            keep.add(index)
    return keep


def current_fingerprint():
    sys.path.insert(0, HERE)
    import scorer
    return scorer.fingerprint()


def compact():
    """Archives and rewrites runs.log; returns (lines before, lines after, kept copies removed)."""
    update()
    with open(RUNS_LOG, encoding='utf-8') as handle:
        raw = handle.readlines()
    parsed = [parse(line) for line in raw]
    keep = keep_lines(parsed, wave_prefixes(), current_fingerprint())
    os.makedirs(ARCHIVE, exist_ok=True)
    stamp = time.strftime('%Y%m%d-%H%M%S')
    archive = os.path.join(ARCHIVE, f'runs-{stamp}.log.gz')
    with open(RUNS_LOG, 'rb') as source, gzip.open(archive, 'wb') as target:
        shutil.copyfileobj(source, target)
    with open(RUNS_LOG + '.tmp', 'w', encoding='utf-8') as handle:
        handle.writelines(raw[index] for index in sorted(keep))
    os.replace(RUNS_LOG + '.tmp', RUNS_LOG)
    write_offset(os.path.getsize(RUNS_LOG))
    return len(raw), len(keep), prune_kept(), archive


def prune_kept():
    """Removes the kept copies (work/matching/kept) that no line of runs.log, no history row and no source of nonmatching/ names; returns how many."""
    kept_dir = os.path.join(ROOT, 'work', 'matching', 'kept')
    if not os.path.isdir(kept_dir):
        return 0
    wanted = set()
    with open(RUNS_LOG, encoding='utf-8') as handle:
        for line in handle:
            fields = line.rstrip('\n').split('\t')
            if len(fields) >= 6:
                wanted.add(os.path.basename(fields[5]))
    for row in read_rows().values():
        wanted.add(os.path.basename(row['best_kept']))
    removed = 0
    for name in os.listdir(kept_dir):
        if name not in wanted:
            os.remove(os.path.join(kept_dir, name))
            removed += 1
    return removed


def summarize(address, rows=None):
    """{tries, arms, best, since_progress, zeros, first_time, last_time, best_kept, best_fingerprint} of one function, or None without history.
    `rows` is read_rows() (pass it when asking about many functions). `best` is the lowest score ever logged, under any toolchain."""
    rows = read_rows() if rows is None else rows
    row = rows.get(address)
    if row is None:
        return None
    return {'tries': int(row['tries']), 'arms': len([arm for arm in row['arms'].split(',') if arm]), 'zeros': int(row['zeros']),
            'first_time': int(row['first_time']), 'last_time': int(row['last_time']), 'best': int(row['best']) if row['best'] != '' else None,
            'since_progress': int(row['since_progress']), 'latched': row['exhausted'] == '1', 'best_kept': row['best_kept'], 'best_fingerprint': row['best_fingerprint']}


def exhausted(address, rows=None, floors=None):
    """The one-line reason when this open function was tried enough without progress (the rule held at some point and nothing has cleared it), else ''.
    `floors` is registry_best() (pass it when asking about many functions); a function not in it (matched, no score, a best of 0) is never exhausted."""
    floors = registry_best() if floors is None else floors
    summary = summarize(address, rows)
    if not summary or address not in floors or not summary['latched']:
        return ''
    return f"{summary['tries']} runs over {summary['arms']} arms, registry best {floors[address]}, no progress in the last {summary['since_progress']} runs"


def main():
    parser = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = parser.add_subparsers(dest='command', required=True)
    sub.add_parser('update')
    sub.add_parser('compact')
    sub.add_parser('summary')
    sub.add_parser('rebuild').add_argument('archive')
    replaying = sub.add_parser('replay')
    replaying.add_argument('archive', nargs='?', help='a gzipped full log (default: the newest in work/matching/archive)')
    replaying.add_argument('--sweep', action='store_true', help=f'also try {len(SWEEP)} other thresholds')
    show = sub.add_parser('show')
    show.add_argument('address', type=lambda text: int(text, 16))
    arguments = parser.parse_args()
    if arguments.command == 'update':
        print(f'{update()} new run line(s) folded into {os.path.relpath(HISTORY, ROOT)}')
    elif arguments.command == 'compact':
        before, after, removed, archive = compact()
        print(f'runs.log {before} -> {after} lines; {removed} kept copies removed; full log archived at {os.path.relpath(archive, ROOT)}')
    elif arguments.command == 'replay':
        archive = arguments.archive or max((os.path.join(ARCHIVE, name) for name in os.listdir(ARCHIVE)), default=None)
        if not archive or not os.path.exists(FUNCTIONS):
            sys.exit('replay needs a gzipped full log (work/matching/archive) and the registry (data/matching/functions.tsv)')
        thresholds = [(MIN_TRIES, MIN_ARMS, STAGNANT)] + [row for row in SWEEP if row != (MIN_TRIES, MIN_ARMS, STAGNANT)] * arguments.sweep
        print(f'{os.path.relpath(archive, ROOT)}: the rule run over each function\'s history; progress = a new lowest score under the same toolchain, or a new toolchain')
        print(f'{"tries/arms/stagnant":22} {"matched blocked":>20} {"open flagged":>16} {"share flagged that never matched":>34}')
        for tries, arms, stagnant, blocked_matched, matched_total, flagged, open_total in replay(archive, thresholds):
            share = flagged / (flagged + blocked_matched) if flagged + blocked_matched else 0
            print(f'{str((tries, arms, stagnant)):22} {f"{blocked_matched} of {matched_total}":>20} {f"{flagged} of {open_total}":>16} {share:34.2f}')
    elif arguments.command == 'rebuild':
        print(f'{rebuild(arguments.archive)} run line(s) folded into {os.path.relpath(HISTORY, ROOT)}')
    elif arguments.command == 'show':
        rows = read_rows()
        floors = registry_best()
        summary = summarize(arguments.address, rows)
        if not summary:
            print(f'0x{arguments.address:06X}: no history')
            return 0
        print(f'0x{arguments.address:06X}: ' + ', '.join(f'{key} {value}' for key, value in summary.items()) + f', registry best {floors.get(arguments.address, "-")}')
        print(exhausted(arguments.address, rows, floors) or 'not exhausted')
    else:
        rows = read_rows()
        floors = registry_best()
        addresses = sorted(rows)
        flagged = [address for address in addresses if exhausted(address, rows, floors)]
        print(f'{len(addresses)} functions with history, {len(flagged)} exhausted (>= {MIN_TRIES} runs, {MIN_ARMS} arms, {STAGNANT} since progress)')
    return 0


if __name__ == '__main__':
    sys.exit(main())
