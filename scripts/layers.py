#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""layers.py [--summary]: the layer of every function, for a port (ROADMAP item 4).

`layer_of(address)` answers `platform`, `engine` or `game` from where the function sits in retail: its module (config/recovered/modules.tsv, the
Sly 1 file tokens of the run it belongs to) and config/us/categories.json (`layers`). The SDK range is platform. A run of Sly 2-only code
(`new_<address>`) takes the layer of the run before it, as the objdiff categories do, except after a platform run (engine then). `layer_modules` overrides single modules. Approximate by construction, like the categories: a module
run can mix files, and the table is meant to be edited. `--summary` prints the bytes and functions per layer from the registry."""
import bisect
import csv
import json
import os
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
LAYERS = ('platform', 'engine', 'game')


def load():
    categories = json.load(open(os.path.join(ROOT, 'config', 'us', 'categories.json'), encoding='utf-8'))
    with open(os.path.join(ROOT, 'config', 'recovered', 'modules.tsv'), encoding='utf-8', newline='') as handle:
        entries = sorted((int(row['sly2_entry'], 16), row['module']) for row in csv.DictReader(handle, delimiter='\t'))
    return categories, entries


def layer_of_module(module, categories):
    """Layer of one module name, or None for a Sly 2-only run (it takes the previous run's)."""
    config = categories['layers']
    if module == 'sdk':
        return 'platform'
    if module in config['layer_modules']:
        return config['layer_modules'][module]
    if module.startswith('new_'):
        return None
    tokens = module.split('+')
    first = tokens[0]
    if first in config['platform_files']:
        return 'platform'
    subsystem = categories['modules'].get(module) or categories['files'].get(first) or categories['files'].get(tokens[-1])
    return 'game' if subsystem in config['game_subsystems'] else 'engine'


def layer_function():
    categories, entries = load()
    addresses = [address for address, _ in entries]
    resolved = []
    previous = 'engine'
    for _, module in entries:
        layer = layer_of_module(module, categories)
        if layer is None:
            layer = 'engine' if previous == 'platform' else previous
        previous = layer
        resolved.append(layer)

    def layer_of(address):
        return resolved[max(bisect.bisect_right(addresses, address) - 1, 0)]
    return layer_of


def main():
    layer_of = layer_function()
    totals = {layer: [0, 0] for layer in LAYERS}
    with open(os.path.join(ROOT, 'config', 'matching', 'function_registry.tsv'), encoding='utf-8', newline='') as handle:
        for row in csv.DictReader(handle, delimiter='\t'):
            total = totals[layer_of(int(row['address'], 16))]
            total[0] += 1
            total[1] += int(row['size'] or 0)
    for layer in LAYERS:
        print('%-9s %5d functions %8d bytes' % (layer, totals[layer][0], totals[layer][1]))
    return 0


if __name__ == '__main__':
    sys.exit(main())
