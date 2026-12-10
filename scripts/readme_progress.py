#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""readme_progress.py [--check]: rewrites the progress table of README.md (between the `progress:begin` and `progress:end` markers) from
progress/us/report.json and progress/eu/report.json, the objdiff reports `make objdiff` and `make pal` write. With --check it exits 1
when the README is not current. Names, addresses and sizes only."""
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
README = ROOT / 'README.md'
PATTERN = re.compile(r'(<!-- progress:begin[^>]*-->\n).*?(<!-- progress:end -->)', re.DOTALL)


def inline_to_match():
    """{'functions', 'bytes'} of config/us/inline_functions.tsv not matched yet (not in src/MANIFEST.tsv)."""
    listing = ROOT / 'config' / 'us' / 'inline_functions.tsv'
    manifest = ROOT / 'src' / 'MANIFEST.tsv'
    matched = {int(line.split('\t')[0], 16) for line in manifest.read_text(encoding='utf-8').splitlines()[1:] if line} if manifest.exists() else set()
    found = {'functions': 0, 'bytes': 0}
    for line in (listing.read_text(encoding='utf-8').splitlines()[1:] if listing.exists() else []):
        address, _, size, _ = line.split('\t')
        if int(address, 16) not in matched:
            found['functions'] += 1
            found['bytes'] += int(size)
    return found


def scheduling_helper_sources():
    """[path] of the sources in src/ that use the scheduling helpers of include/ps2inline.h (the pilot of 2026-11-30)."""
    helper = re.compile(r'\b(?:SchedulingBarrier\s*\(|REGISTER_FENCE(?:_FLOAT)?\s*\()')
    return [path for path in sorted((ROOT / 'src').rglob('*')) if path.suffix in ('.c', '.cpp')
            and any(helper.search(line.split('//')[0]) for line in path.read_text(encoding='utf-8', errors='replace').split('\n'))]


def save_setter_sources():
    """[path] of the sources in src/ that call a save-data member helper of include/gamesave.h (SAVEDATA::SetInt, SetBool, SetFloat: members that
    never read `this`, ruled 2026-12-10)."""
    helper = re.compile(r'\bB_003D4A60\s*\.\s*Set(?:Int|Bool|Float)\s*\(')
    return [path for path in sorted((ROOT / 'src').rglob('*')) if path.suffix in ('.c', '.cpp')
            and any(helper.search(line.split('//')[0]) for line in path.read_text(encoding='utf-8', errors='replace').split('\n'))]


def table():
    blocked = {'functions': 0, 'bytes': 0}
    blockers = ROOT / 'progress' / 'us' / 'blockers.json'
    if blockers.exists():
        blocked = json.loads(blockers.read_text(encoding='utf-8'))
    inline = inline_to_match()
    original = {'bytes': 0}
    original_path = ROOT / 'progress' / 'us' / 'original_data.json'
    if original_path.exists():
        original = json.loads(original_path.read_text(encoding='utf-8'))
    rows = ['| Version | Code matched | Functions matched | Data matched | Original assembly and data, outside the count | C with inline assembly to match |',
            '| :--- | ---: | ---: | ---: | ---: | ---: |']
    for label, path in (('NTSC-U `SCUS_973.16`', 'progress/us/report.json'), ('PAL `SCES_525.29`', 'progress/eu/report.json')):
        report = ROOT / path
        if not report.exists():
            continue
        measures = json.loads(report.read_text(encoding='utf-8'))['measures']
        total = int(measures['total_code'])
        matched = int(measures['matched_code'])
        total_data = int(measures.get('total_data', 0))
        data = '%.2f%% (%s of %s bytes)' % (float(measures.get('matched_data_percent', 0)), measures.get('matched_data', 0), total_data) if int(measures.get('matched_data', 0)) else 'not measured'
        rows.append('| %s | %.2f%% (%s of %s bytes) | %s of %s | %s | %s functions, %s bytes; %s bytes of data | %s functions, %.2f%% |' % (
            label, float(measures['matched_code_percent']), matched, total, measures['matched_functions'], measures['total_functions'], data,
            blocked['functions'], blocked['bytes'], original['bytes'], inline['functions'], 100 * inline['bytes'] / total))
    note = ('A function counts when `make elf` links its C and the image still equals retail byte for byte; for PAL, when the same C also reproduces '
            "PAL's code. Permanent blockers that are final (a VU0 or COP0 instruction, hand-written assembly, or a remnant that is not a function: "
            '`config/us/blockers.tsv`, [docs/build/vu0-mmi.md](docs/build/vu0-mmi.md)) stay original assembly for good, so they are left out of '
            'the totals above: they are neither matched nor unmatched, and the column before the last counts them. '
            'The same goes for the data no C global can '
            'define (`config/us/original_data.tsv`: the IOP modules, the VU microprograms and the machine code the SDK copies into kernel memory): '
            'it is left out of the data totals and counted in that column. '
            'Functions with MMI instructions '
            'stay in the totals as unmatched until the shared helpers rule on them, and so do the SDK functions that use `$gp` as an ordinary '
            'register (kind `gp`) until a ruling on them. Compiled C that needs a shared inline-assembly helper for an '
            'instruction GCC cannot emit (`config/us/inline_functions.tsv`, [docs/build/inline-asm-helpers.md](docs/build/inline-asm-helpers.md)) '
            'is work to do; the last column counts those not matched yet.')
    helpers = scheduling_helper_sources()
    if helpers:
        note += (' %d of the matched sources use a scheduling helper (an empty fence or barrier, a pilot of 2026-11-30, closed at two sources, '
                 '[docs/toolchain/fence-search.md](docs/toolchain/fence-search.md)); they count as matched, because their bytes are retail\'s, '
                 'and are shown here so the figure stays honest.' % len(helpers))
    setters = save_setter_sources()
    if setters:
        note += (' %d source files store save data through a member helper that never reads `this` (`// this-ok:`, a ruling of 2026-12-10, '
                 '[docs/contributing/exceptions.md](docs/contributing/exceptions.md)); they count as matched too.' % len(setters))
    return '\n'.join(rows) + '\n\n' + note + '\n'


def main():
    text = README.read_text(encoding='utf-8')
    if not PATTERN.search(text):
        sys.exit('README.md has no progress:begin / progress:end markers')
    updated = PATTERN.sub(lambda match: match.group(1) + table() + match.group(2), text)
    if '--check' in sys.argv:
        return 0 if updated == text else 1
    README.write_text(updated, encoding='utf-8')
    return 0


if __name__ == '__main__':
    sys.exit(main())
