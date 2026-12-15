#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""sly1_nearsearch.py [--min COSINE] [--control] - Sly 1 functions that look like unmatched Sly 2 functions, found from the machine code alone.

  .venv/bin/python scripts/matching/sly1_nearsearch.py --control      (from the repository root)

`config/recovered/matches.tsv` pairs a Sly 2 function with a Sly 1 one by name and structure; only some unmatched functions have a pair.
This ranks every Sly 1 function that has a C body (work/matching/sly1seed/bodies.json) against a Sly 2 function by the cosine of their
opcode trigrams (register names and immediates ignored), size within a factor of 1.5, and prints the best few. The idea, and the control,
come from rac3-decomp's opcode-level near-twin search (docs/contributing/LESSONS.md, "Cross-game twins").

--control: leave-one-out on the pairs of matches.tsv whose Sly 2 side is matched: how often the known partner is the top candidate, per
cosine band. A heuristic is trusted only as far as this says."""
import argparse
import collections
import csv
import json
import math
import os
import struct

import rabbitizer

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))


def load_segments(path):
    data = open(path, 'rb').read()
    program_header_offset = struct.unpack_from('<I', data, 0x1C)[0]
    entry_size, count = struct.unpack_from('<HH', data, 0x2A)
    segments = []
    for index in range(count):
        kind, offset, virtual, _, file_size, _, _, _ = struct.unpack_from('<8I', data, program_header_offset + index * entry_size)
        if kind == 1:
            segments.append((virtual, offset, file_size))
    return data, segments


def opcodes(image, address, size):
    data, segments = image
    for virtual, offset, file_size in segments:
        if virtual <= address < virtual + file_size:
            words = struct.unpack_from('<%dI' % (size // 4), data, offset + address - virtual)
            return [rabbitizer.Instruction(word, address + 4 * position).getOpcodeName() for position, word in enumerate(words)]
    return []


def trigrams(sequence):
    grams = collections.Counter(zip(sequence, sequence[1:], sequence[2:])) or collections.Counter([tuple(sequence)])
    return grams, math.sqrt(sum(count * count for count in grams.values())) or 1.0


def cosine(left, right):
    (grams_a, norm_a), (grams_b, norm_b) = left, right
    small, large = (grams_a, grams_b) if len(grams_a) <= len(grams_b) else (grams_b, grams_a)
    return sum(count * large.get(gram, 0) for gram, count in small.items()) / (norm_a * norm_b)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--min', type=float, default=0.9)
    parser.add_argument('--margin', type=float, default=0.05, help='the best candidate must beat the second by this much')
    parser.add_argument('--pairs-out', help='write the found pairs here in matches.tsv layout (sly1_seed_run.py reads it with SLY1_PAIRS)')
    parser.add_argument('--control', action='store_true')
    arguments = parser.parse_args()
    sly1_image = load_segments(os.path.join(ROOT, 'work', 'elf', 'SCUS_971.98'))
    sly2_image = load_segments(os.path.join(ROOT, 'work', 'elf', 'SCUS_973.16'))
    bodies = json.load(open(os.path.join(ROOT, 'work', 'matching', 'sly1seed', 'bodies.json')))
    sly1_rows = {int(row['address'], 16): int(row['size']) for row in csv.DictReader(open(os.path.join(ROOT, 'work', 'sly1-decomp', 'config', 'us', 'functions.tsv')), delimiter='\t')}
    sly1 = {}
    for key in bodies:
        address = int(key, 16)
        if address in sly1_rows and sly1_rows[address] >= 16:
            sly1[address] = (sly1_rows[address], trigrams(opcodes(sly1_image, address, sly1_rows[address])))
    sly2_rows = {int(row['address'], 16): row for row in csv.DictReader(open(os.path.join(ROOT, 'data', 'matching', 'functions.tsv')), delimiter='\t')}
    pairs = {}
    for row in csv.DictReader(open(os.path.join(ROOT, 'config', 'recovered', 'matches.tsv')), delimiter='\t'):
        pairs[int(row['sly2_entry'], 16)] = int(row['sly1_entry'], 16)

    def ranked(address, exclude=None):
        size = int(sly2_rows[address]['size'])
        features = trigrams(opcodes(sly2_image, address, size))
        scores = [(cosine(features, candidate), candidate_address) for candidate_address, (candidate_size, candidate) in sly1.items()
                  if candidate_address != exclude and size / 1.5 <= candidate_size <= size * 1.5]
        return sorted(scores, reverse=True)[:3]

    if arguments.control:
        bands = collections.defaultdict(lambda: [0, 0])
        for address, partner in pairs.items():
            if address in sly2_rows and sly2_rows[address]['status'] == 'matched' and partner in sly1 and int(sly2_rows[address]['size']) >= 16:
                top = ranked(address)
                if len(top) > 1 and top[0][0] - top[1][0] >= arguments.margin:
                    band = min(int(top[0][0] * 20) / 20, 0.95)
                    bands[band][0] += 1
                    bands[band][1] += top[0][1] == partner
        for band in sorted(bands):
            total, hit = bands[band]
            print(f'top cosine {band:.2f}+: {total:4d} functions, partner is top for {hit:4d} ({100 * hit / total:.0f}%)')
        return
    found = 0
    pairs_out = []
    for address in sorted(sly2_rows):
        row = sly2_rows[address]
        if row['status'] not in ('tried', 'todo') or address in pairs or int(row['size']) < 16:
            continue
        top = ranked(address)
        if len(top) > 1 and top[0][0] >= arguments.min and top[0][0] - top[1][0] >= arguments.margin:
            found += 1
            pairs_out.append({'sly2_entry': hex(address), 'sly1_entry': hex(top[0][1]), 'name': bodies[hex(top[0][1])]['name'], 'method': 'opcode', 'score': f'{top[0][0]:.3f}'})
            print(f'0x{address:X}\t{row["name"]}\t{row["size"]}\tbest {row["best"]}\t' + '\t'.join(f'0x{candidate:X} {bodies[hex(candidate)]["name"]} {score:.3f}' for score, candidate in top))
    if arguments.pairs_out:
        with open(arguments.pairs_out, 'w', newline='') as handle:
            writer = csv.DictWriter(handle, ['sly2_entry', 'sly1_entry', 'name', 'method', 'score'], delimiter='\t')
            writer.writeheader()
            writer.writerows(pairs_out)
    print(f'{found} unmatched unpaired functions with a Sly 1 candidate at cosine >= {arguments.min}')


if __name__ == '__main__':
    main()
