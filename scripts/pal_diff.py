#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""pal_diff.py - lists what differs between the US and PAL executables: functions and data.

  .venv/bin/python scripts/pal_diff.py        (after `make pal`; needs both executables and build/splat)

config/eu/function_diff.tsv: every function of config/eu/c_status.tsv whose C does not count for PAL, and every PAL `.text` range that no
US function is paired with. config/eu/data_status.tsv: the data totals pal_report.py shows. config/eu/data_diff.tsv: every data symbol (a Splat label of the US build) of `.rodata` and `.data` that is not
byte-identical in PAL, and every PAL range without a US counterpart. The two sections are aligned word by word with addresses replaced by
one token, so moved pointers do not count as changes. A symbol is `relocated` (only address words differ, each pointing at its target's PAL
counterpart), `retargeted` (an address word does not, or the counterpart is unknown), `changed` (other words differ) or `removed`; a PAL-only range is `added`. The alignment is checked against config/eu/addresses.tsv, derived independently from code.
Only addresses, names, sizes and counts are written: no retail bytes."""
import bisect
import csv
import difflib
import glob
import os
import re
import struct
import sys
from collections import Counter

from elftools.elf.elffile import ELFFile

LAB = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
sys.path.insert(0, os.path.join(LAB, 'scripts', 'build'))
import original_data  # noqa: E402

LABEL = re.compile(r'^[gd]label (\S+)\n(?:\s*\n)*\s+/\* [0-9A-F]+ ([0-9A-F]{8})', re.M)
SECTIONS = ('.rodata', '.data')
POINTER = 'pointer'


def load(path):
    """{section name: (address, size, words or None for a section without file bytes)}."""
    sections = {}
    with open(path, 'rb') as handle:
        for section in ELFFile(handle).iter_sections():
            if section['sh_addr']:
                words = None
                if section['sh_type'] != 'SHT_NOBITS':
                    data = section.data()
                    words = list(struct.unpack(f'<{len(data) // 4}I', data[:len(data) // 4 * 4]))
                sections[section.name] = (section['sh_addr'], section['sh_size'], words)
    return sections


def normalise(words, sections):
    """The words with every address into a loaded section replaced by one token."""
    ranges = [(address, address + size) for name, (address, size, _) in sections.items() if name != '.stack']
    return [POINTER if any(low <= word < high for low, high in ranges) else word for word in words]


def align(us_words, other_words):
    """{US word index: PAL word index} and the PAL word ranges nothing maps to."""
    matcher = difflib.SequenceMatcher(None, us_words, other_words, autojunk=False)
    mapping, added = {}, []
    for tag, us_low, us_high, other_low, other_high in matcher.get_opcodes():
        if tag in ('equal', 'replace'):
            paired = min(us_high - us_low, other_high - other_low)
            for offset in range(paired):
                mapping[us_low + offset] = other_low + offset
            other_low += paired
        if other_high > other_low:
            added.append((other_low, other_high))
    return mapping, added


def us_labels():
    """{address: name} of the labels in the US data assembly."""
    labels = {}
    for path in glob.glob(os.path.join(LAB, 'build', 'splat', 'asm', 'data', '**', '*.s'), recursive=True):
        with open(path, encoding='utf-8') as handle:
            for name, address in LABEL.findall(handle.read()):
                labels[int(address, 16)] = name
    return labels


def classify(indices, mapping, us, other, us_normal, other_normal, expected=None):
    """(status, words that differ beyond an address, address words that moved, PAL word index or None) of one symbol. `expected` gives the
    PAL address a US address has, from another source (None when unknown): a moved address that is not it makes the symbol `retargeted`."""
    paired = [(index, mapping[index]) for index in indices if index in mapping]
    if not paired:
        return 'removed', len(indices), 0, None
    changed = sum(us_normal[index] != other_normal[there] for index, there in paired) + len(indices) - len(paired)
    moved = sum(us_normal[index] == other_normal[there] == POINTER and us[index] != other[there] for index, there in paired)
    changed += max(0, paired[-1][1] - paired[0][1] - (paired[-1][0] - paired[0][0]))  # words PAL inserts inside the symbol
    status = 'changed' if changed else 'relocated' if moved else 'identical'
    if status != 'changed' and expected is not None and any(
            us_normal[index] == POINTER and us[index] != other[there] and expected(us[index]) != other[there] for index, there in paired):
        status = 'retargeted'
    return status, changed, moved, paired[0][1]


def inside_functions():
    """A lookup of the PAL address of a US code address: its function's counterpart plus the same offset (jump table targets)."""
    functions = sorted((int(row['us_address'], 16), int(row['size']), int(row['other_address'], 16))
                       for row in read_tsv('map.tsv') if row['status'] != 'none')
    starts = [start for start, _, _ in functions]

    def lookup(address):
        index = bisect.bisect_right(starts, address) - 1
        if index < 0:
            return None
        start, size, other = functions[index]
        return other + address - start if address < start + size else None

    return lookup


def code_and_bss_pairs():
    """{US address: PAL address} of the functions (map.tsv) and of the addresses the matched code uses (addresses.tsv)."""
    pairs = {int(row['us_address'], 16): int(row['other_address'], 16) for row in read_tsv('addresses.tsv')}
    pairs.update({int(row['us_address'], 16): int(row['other_address'], 16) for row in read_tsv('map.tsv') if row['status'] != 'none'})
    return pairs


def data_rows(us_sections, other_sections):
    labels = us_labels()
    addresses = sorted(labels)
    aligned, mapped = {}, {}
    for section in SECTIONS:
        us_address, _, us_words = us_sections[section]
        other_address, _, other_words = other_sections[section]
        us_normal, other_normal = normalise(us_words, us_sections), normalise(other_words, other_sections)
        mapping, added = align(us_normal, other_normal)
        aligned[section] = (us_normal, other_normal, mapping, added)
        mapped.update({us_address + 4 * index: other_address + 4 * there for index, there in mapping.items()})
    pairs, code = code_and_bss_pairs(), inside_functions()

    def expected(address):
        aligned_word = mapped.get(address & ~3)
        if aligned_word is not None:
            return aligned_word + (address & 3)
        return pairs[address] if address in pairs else code(address)

    rows, summary = [], []
    for section in SECTIONS:
        us_address, us_size, us_words = us_sections[section]
        other_address, other_size, other_words = other_sections[section]
        us_normal, other_normal, mapping, added = aligned[section]
        inside = addresses[bisect.bisect_left(addresses, us_address):bisect.bisect_left(addresses, us_address + len(us_words) * 4)]
        starts = sorted({us_address, *inside})
        counts = Counter()
        for start, end in zip(starts, starts[1:] + [us_address + len(us_words) * 4]):
            indices = range((start - us_address) // 4, (end - us_address + 3) // 4)
            status, changed, moved, there = classify(indices, mapping, us_words, other_words, us_normal, other_normal, expected)
            counts[status] += 1
            if status != 'identical':
                rows.append((section, f'{start:#x}', labels.get(start, ''), '' if there is None else f'{other_address + 4 * there:#x}',
                             end - start, status, changed * 4, moved * 4))
        for low, high in added:
            rows.append((section, '', '', f'{other_address + 4 * low:#x}', (high - low) * 4, 'added', (high - low) * 4, 0))
        summary.append(f'{section}: US {us_size} bytes, PAL {other_size}; symbols {dict(counts)}; '
                       f'PAL-only {sum(high - low for low, high in added) * 4} bytes in {len(added)} ranges')
    return rows, summary, mapped


def read_tsv(name):
    with open(os.path.join(LAB, 'config', 'eu', name), encoding='utf-8') as handle:
        return list(csv.DictReader(handle, delimiter='\t'))


def data_status(rows, us_sections, other_sections, original):
    """(section, countable PAL bytes, matched bytes) for the PAL report: `original` data (config/us/original_data.tsv) is left out as
    in the US report; a symbol counts when it is identical or only its addresses moved to their counterparts."""
    for section in SECTIONS:
        us_address, us_size, _ = us_sections[section]
        inside = [row for row in original if us_address <= row['address'] < us_address + us_size]
        excluded = sum(row['size'] for row in inside)
        unmatched = sum(size for name, start, _, _, size, status, _, _ in rows
                        if name == section and status in ('changed', 'retargeted', 'removed')
                        and not any(row['address'] <= int(start, 16) < row['address'] + row['size'] for row in inside))
        yield section, other_sections[section][1] - excluded, us_size - excluded - unmatched


def function_rows(us_sections, other_sections):
    pairs, statuses = read_tsv('map.tsv'), read_tsv('c_status.tsv')
    sizes = {int(row['us_address'], 16): int(row['size']) for row in pairs}
    rows = []
    for row in statuses:
        if row['score'] == '0' and row['addresses'] == 'ok':
            continue
        reason = 'no-pair' if not row['score'] else 'code' if row['score'] != '0' else 'addresses'
        rows.append((row['us_address'].lower(), row['name'], row['other_address'].lower(), sizes.get(int(row['us_address'], 16), ''),
                     reason, row['score'], row['addresses']))
    # PAL text covered by no pair
    text_address, _, text_words = other_sections['.text']
    covered = [False] * len(text_words)
    for row in pairs:
        if row['status'] != 'none':
            start = (int(row['other_address'], 16) - text_address) // 4
            for index in range(start, min(start + int(row['size']) // 4, len(covered))):
                covered[index] = True
    index = 0
    while index < len(covered):
        end = index
        while end < len(covered) and not covered[end] and (text_words[end] or end > index):
            end += 1
        if end > index:
            rows.append(('', '', f'{text_address + 4 * index:#x}', (end - index) * 4, 'pal-only', '', ''))
        index = max(end, index + 1)
    return rows


def write(path, header, rows):
    with open(os.path.join(LAB, path), 'w', encoding='utf-8', newline='') as handle:
        writer = csv.writer(handle, delimiter='\t', lineterminator='\n')
        writer.writerow(header)
        writer.writerows(rows)


def main():
    us_sections = load(os.path.join(LAB, 'work', 'elf', 'SCUS_973.16'))
    other_sections = load(os.path.join(LAB, 'work', 'elf', 'SCES_525.29'))
    functions = function_rows(us_sections, other_sections)
    write('config/eu/function_diff.tsv', ('us_address', 'name', 'other_address', 'size', 'reason', 'score', 'addresses'), functions)
    for reason, count in sorted(Counter(row[4] for row in functions).items()):
        print(f'functions {reason}: {count}, {sum(int(row[3] or 0) for row in functions if row[4] == reason)} bytes')

    data, summary, mapped = data_rows(us_sections, other_sections)
    write('config/eu/data_diff.tsv', ('section', 'us_address', 'name', 'other_address', 'size', 'status', 'changed_bytes', 'moved_address_bytes'), data)
    original = original_data.read(os.path.join(LAB, 'config', 'us', 'original_data.tsv'))
    write('config/eu/data_status.tsv', ('section', 'total', 'matched'), data_status(data, us_sections, other_sections, original))
    print('\n'.join(summary))
    for section in ('.vutext', '.irx'):
        us_words, other_words = us_sections[section][2], other_sections[section][2]
        print(f'{section}: {sum(a != b for a, b in zip(us_words, other_words)) * 4} bytes differ of {len(us_words) * 4}')
    for section in ('.sbss', '.bss'):
        print(f'{section}: US {us_sections[section][1]} bytes, PAL {other_sections[section][1]}')
    control = [(int(row['us_address'], 16), int(row['other_address'], 16)) for row in read_tsv('addresses.tsv')]
    checked = [(mapped[us], other) for us, other in control if us in mapped]
    print(f'alignment control (addresses.tsv): {sum(a == b for a, b in checked)} of {len(checked)} agree')


if __name__ == '__main__':
    main()
