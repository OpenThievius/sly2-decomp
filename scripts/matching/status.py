#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""status.py show ADDRESS | due [LEVER] | open [MAXSCORE] | check - why a function is not taken by default, from one place.

  python3 scripts/matching/status.py show 0x1B6CC0     every reason the queue tools would give for this function
  python3 scripts/matching/status.py due [LEVER]       the soft rows a measured lever may unlock (all levers, or one)
  python3 scripts/matching/status.py open [MAXSCORE]   the drafts that are open work: state `draft` in config/matching/function_registry.tsv, not history-exhausted (best score first)
  python3 scripts/matching/status.py check             validate config/matching/function_status.tsv and levers.tsv (CI runs it on the committed files; with the local registry it also finds rows of matched functions)

A function is left out of the work queues, searches and waves for one of these reasons, checked in this order:

  1. `config/matching/function_status.tsv` (committed, one row per function that someone measured or read):
       kind `hard`    never C: a $gp access, hand-written code, a remnant or fragment. Stays original assembly.
       kind `helper`  needs a shared helper that `include/ps2inline.h` / `vu0inline.h` does not have yet.
       kind `soft`    a measured give-up: a scheduling or allocation tie, or a toolchain limit. `class` says which, `unlock` says what would justify a retry.
     `semantics` and `fpu` hold the one line of what the function computes, for a later port (AGENTS.md "Blockers get one line of semantics").
  2. `config/us/blockers.tsv` (`make blockers`): the permanent blockers found from the instructions (VU0, MMI, COP0, system, remnant). Derived, never
     copied into function_status.tsv.
  3. the run history (`history.py`, local): an open function with at least 100 runs over 3 arms and 75 since its last progress gets `exhausted` (it latches until its registry best improves), computed when asked. It is
     a measure of effort, not proof, and is never written to a committed file.

`config/matching/levers.tsv` lists the findings that may unlock soft rows: an id, a date, the classes it applies to, the finding and its evidence.
A lever counts only once `measured` is `yes` (AGENTS.md: "a lever measured against a control that took another function of its class to 0, or a
toolchain change measured on two functions"). A soft row whose `reviewed` date is before a measured lever of its class is *due*: `claim.py init
--unlock lever:<id>` queues exactly those. A row with no `reviewed` date predates the registry: every measured lever of its class makes it due.
Another wording and a stronger model are not findings."""
import csv
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
STATUS = os.path.join(ROOT, 'config', 'matching', 'function_status.tsv')
LEVERS = os.path.join(ROOT, 'config', 'matching', 'levers.tsv')
BLOCKERS = os.path.join(ROOT, 'config', 'us', 'blockers.tsv')
NOTES = os.path.join(ROOT, 'data', 'matching', 'notes')
FUNCTIONS = os.path.join(ROOT, 'data', 'matching', 'functions.tsv')
FIELDS = ['address', 'name', 'kind', 'class', 'reason', 'evidence', 'unlock', 'reviewed', 'semantics', 'fpu']
LEVER_FIELDS = ['id', 'date', 'applies_to', 'finding', 'evidence', 'measured']
KINDS = ('hard', 'helper', 'soft')
DATE = re.compile(r'^\d{4}-\d{2}-\d{2}$')


def configure(root):
    """Points the module at another repository root (the tests build a temporary one)."""
    global ROOT, STATUS, LEVERS, BLOCKERS, NOTES, FUNCTIONS
    ROOT = root
    STATUS = os.path.join(root, 'config', 'matching', 'function_status.tsv')
    LEVERS = os.path.join(root, 'config', 'matching', 'levers.tsv')
    BLOCKERS = os.path.join(root, 'config', 'us', 'blockers.tsv')
    NOTES = os.path.join(root, 'data', 'matching', 'notes')
    FUNCTIONS = os.path.join(root, 'data', 'matching', 'functions.tsv')


def read_table(path):
    if not os.path.exists(path):
        return []
    with open(path, encoding='utf-8') as handle:
        return list(csv.DictReader(handle, delimiter='\t'))


def rows():
    """{address: row} of function_status.tsv."""
    return {int(row['address'], 16): row for row in read_table(STATUS)}


def levers():
    """{id: row} of levers.tsv."""
    return {row['id']: row for row in read_table(LEVERS)}


def blockers():
    """{address: kind} of config/us/blockers.tsv."""
    return {int(row['address'], 16): row['kind'] for row in read_table(BLOCKERS)}


def applies(lever, row):
    return row['class'] in [part.strip() for part in lever['applies_to'].split(',')] or lever['applies_to'].strip() == '*'


def due(row, known=None):
    """The ids of the measured levers that make this soft row worth a retry: of its class and newer than its last review."""
    if row['kind'] != 'soft':
        return []
    known = levers() if known is None else known
    return sorted(identifier for identifier, lever in known.items()
                  if lever['measured'] == 'yes' and applies(lever, row) and (not row['reviewed'] or lever['date'] > row['reviewed']))


def note(address):
    """The path of the local note about this function (data/matching/notes/<ADDRESS>.md), or None."""
    path = os.path.join(NOTES, f'{address:06X}.md')
    return path if os.path.exists(path) else None


def blocked(address, status=None, blocker_table=None, history=None, lever=None, known=None, floors=None):
    """Why this function is not taken by default, or None: {'source', 'kind', 'class', 'reason', 'unlock'}.
    `lever` is a lever id: soft rows due for it are let through. `status`, `blocker_table`, `history` (history.read_rows()), `known` (levers())
    and `floors` (history.registry_best()) may be passed when asking about many functions."""
    status = rows() if status is None else status
    row = status.get(address)
    if row:
        if lever and lever in due(row, known):
            return None
        return {'source': 'function_status.tsv', 'kind': row['kind'], 'class': row['class'], 'reason': row['reason'], 'unlock': row['unlock']}
    blocker_table = blockers() if blocker_table is None else blocker_table
    if address in blocker_table:
        return {'source': 'blockers.tsv', 'kind': 'hard', 'class': blocker_table[address], 'reason': f'permanent blocker ({blocker_table[address]})',
                'unlock': 'none: stays original assembly (docs/build/vu0-mmi.md)'}
    if history is not None:
        sys.path.insert(0, HERE)
        import history as history_module
        reason = history_module.exhausted(address, history, floors)
        if reason:
            return {'source': 'history', 'kind': 'soft', 'class': 'exhausted', 'reason': reason,
                    'unlock': 'a measured lever for this function\'s difference (levers.tsv), or a new reading of retail\'s structure; reordering is not one'}
    return None


def matched():
    """The addresses the local registry (data/matching/functions.tsv, not committed) holds as matched; empty without it."""
    return {int(row['address'], 16) for row in read_table(FUNCTIONS) if row['status'] == 'matched'}


def problems():
    """[message] about function_status.tsv and levers.tsv. Most come from the committed files alone (CI runs them); a row for a function the local
    registry holds as matched is found only where data/matching/functions.tsv exists."""
    found = []
    if not os.path.exists(STATUS):
        return [f'{os.path.relpath(STATUS, ROOT)} is missing']
    table = read_table(STATUS)
    if not table:
        found.append('function_status.tsv has no rows')
    with open(STATUS, encoding='utf-8') as handle:
        header = handle.readline().rstrip('\n').split('\t')
    if header != FIELDS:
        return found + [f'function_status.tsv columns are {header}, expected {FIELDS}']
    known = levers()
    permanent = blockers()
    seen = set()
    for row in table:
        label = f"{row['address']} {row['name']}"
        try:
            address = int(row['address'], 16)
        except ValueError:
            found.append(f'{label}: address is not hex')
            continue
        if address in seen:
            found.append(f'{label}: listed twice')
        seen.add(address)
        if row['kind'] not in KINDS:
            found.append(f"{label}: kind {row['kind']!r} is not one of {KINDS}")
        for column in ('name', 'class', 'reason'):
            if not row[column].strip():
                found.append(f'{label}: empty {column}')
        if row['kind'] == 'soft' and not row['unlock'].strip():
            found.append(f'{label}: a soft row says what would unlock it')
        if row['reviewed'] and not DATE.match(row['reviewed']):
            found.append(f"{label}: reviewed {row['reviewed']!r} is not YYYY-MM-DD")
        if address in permanent and row['kind'] == 'hard':
            found.append(f'{label}: already in config/us/blockers.tsv ({permanent[address]}): the permanent blockers are derived, not copied here')
    for address in sorted(seen & matched()):
        found.append(f'0x{address:06X}: matched in the registry, delete its row')
    for identifier, lever in known.items():
        if not DATE.match(lever['date']):
            found.append(f"lever {identifier}: date {lever['date']!r} is not YYYY-MM-DD")
        if lever['measured'] not in ('yes', 'no'):
            found.append(f"lever {identifier}: measured is yes or no, not {lever['measured']!r}")
        if not lever['evidence'].strip():
            found.append(f'lever {identifier}: no evidence')
    return found


def show(address):
    status = rows()
    history = None
    try:
        sys.path.insert(0, HERE)
        import history as history_module
        history = history_module.read_rows()
        summary = history_module.summarize(address, history)
    except Exception:  # no local history: the committed part still answers
        summary = None
    why = blocked(address, status, history=history)
    print(f'0x{address:06X}: ' + (f"{why['kind']} / {why['class']} ({why['source']}): {why['reason']}\n  unlock: {why['unlock']}" if why else 'not blocked'))
    row = status.get(address)
    if row:
        late = due(row)
        print(f"  reviewed {row['reviewed'] or 'before the registry'}; " + (f"due for lever(s): {', '.join(late)}" if late else 'no measured lever applies'))
        if row['semantics']:
            print(f"  semantics: {row['semantics']}" + (f" (FPU: {row['fpu']})" if row['fpu'] else ''))
    if summary:
        print('  history: ' + ', '.join(f'{key} {value}' for key, value in summary.items() if key != 'best_kept'))
    path = note(address)
    if path:
        print(f'  note: {os.path.relpath(path, ROOT)}')


def open_work(maxscore=None):
    """[(score, address, name, size, tries)] of the drafts that are open work, from the generated registry; history-exhausted ones are left out."""
    history = None
    floors = None
    try:
        sys.path.insert(0, HERE)
        import history as history_module
        history = history_module.read_rows()
        floors = history_module.registry_best()
    except Exception:  # no local history: every draft the registry lists is open
        history_module = None
    found = []
    for row in read_table(os.path.join(ROOT, 'config', 'matching', 'function_registry.tsv')):
        if row['state'] != 'draft' or not row['score'].isdigit() or int(row['score']) == 0:
            continue
        address = int(row['address'], 16)
        tries = 0
        if history_module and history is not None:
            if history_module.exhausted(address, history, floors):
                continue
            tries = (history_module.summarize(address, history) or {}).get('tries', 0)
        if maxscore is None or int(row['score']) <= maxscore:
            found.append((int(row['score']), address, row['name'], int(row['size'] or 0), tries))
    return sorted(found)


def main(argv):
    if not argv or argv[0] not in ('show', 'due', 'check', 'open'):
        sys.exit(__doc__.split('\n\n')[0])
    if argv[0] == 'check':
        found = problems()
        for message in found:
            print(f'function_status: {message}')
        print(f'function_status: {len(rows())} rows, {len(levers())} levers, {len(found)} problem(s)')
        return 1 if found else 0
    if argv[0] == 'open':
        found = open_work(int(argv[1]) if len(argv) > 1 else None)
        for score, address, name, size, tries in found:
            print(f'score {score:4d}  0x{address:06X}  {size:5d} bytes  {tries:4d} tries  {name}')
        print(f'{len(found)} open draft(s)')
        return 0
    if argv[0] == 'due':
        known = levers()
        count = 0
        for address, row in sorted(rows().items()):
            late = [identifier for identifier in due(row, known) if len(argv) < 2 or identifier == argv[1]]
            if late:
                count += 1
                print(f"0x{address:06X} {row['name']} ({row['class']}, reviewed {row['reviewed'] or '-'}): {', '.join(late)}")
        print(f'{count} soft row(s) due')
        return 0
    if len(argv) < 2:
        sys.exit('status.py show ADDRESS')
    show(int(argv[1], 16))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
