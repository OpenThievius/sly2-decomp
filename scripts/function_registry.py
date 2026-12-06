#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""function_registry.py [--write] [--check] [--report]: one row per function, merged from every per-function table, and the
contradictions between those tables.

The per-function state lives in several files (src/MANIFEST.tsv, nonmatching/MANIFEST.tsv, config/us/blockers.tsv,
config/us/inline_functions.tsv, config/matching/function_status.tsv, config/eu/c_status.tsv and, on a machine that has them,
data/matching/functions.tsv and history.tsv). This reads them all, derives one `state` per function and writes
config/matching/function_registry.tsv (--write), a generated view: never edit it. --check fails when two sources contradict each
other or when the written view is stale; --report prints the contradictions without failing.

state, first rule that applies:
  matched    in src/MANIFEST.tsv
  blocker    in blockers.tsv, or a `hard` row of function_status.tsv (permanent: stays original assembly)
  wall       a `soft` row of function_status.tsv
  draft      in nonmatching/MANIFEST.tsv
  asm        none of the above

layer: platform, engine or game, from the function's module (scripts/layers.py, config/us/categories.json `layers`); approximate."""

import argparse
import csv
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layers  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
OUT = os.path.join(ROOT, "config", "matching", "function_registry.tsv")
COLUMNS = ["address", "name", "size", "state", "file", "score", "blocker", "inline", "wall", "pal", "layer"]


def path(*parts):
    return os.path.join(ROOT, *parts)


def table(relative):
    """The rows of a tab-separated table, [] when the file is absent (the local ones)."""
    location = path(relative)
    if not os.path.exists(location):
        return []
    with open(location, encoding="utf-8", newline="") as handle:
        return list(csv.DictReader(handle, delimiter="\t"))


def key(text):
    return int(text, 16)


def functions_in_symbols():
    """{address: size} of every `type:func` entry of symbol_addrs.txt: the committed list of functions."""
    found = {}
    location = path("config", "matching", "symbol_addrs.txt")
    pattern = re.compile(r"=\s*(0x[0-9A-Fa-f]+);.*type:func(?:.*size:(0x[0-9A-Fa-f]+))?")
    if os.path.exists(location):
        with open(location, encoding="utf-8") as handle:
            for line in handle:
                match = pattern.search(line)
                if match:
                    found[key(match.group(1))] = key(match.group(2)) if match.group(2) else 0
    return found


def load():
    """Every source, as {address: row}, plus the local ones when present."""
    sources = {
        "matched": {key(r["address"]): r for r in table("src/MANIFEST.tsv")},
        "draft": {key(r["address"]): r for r in table("nonmatching/MANIFEST.tsv")},
        "blocker": {key(r["address"]): r for r in table("config/us/blockers.tsv")},
        "inline": {key(r["address"]): r for r in table("config/us/inline_functions.tsv")},
        "wall": {key(r["address"]): r for r in table("config/matching/function_status.tsv")},
        "pal": {key(r["us_address"]): r for r in table("config/eu/c_status.tsv")},
        "local": {key(r["address"]): r for r in table("data/matching/functions.tsv")},
        "history": {key(r["address"]): r for r in table("data/matching/history.tsv")},
    }
    return sources


def derive(sources):
    """{address: row} of the registry."""
    symbols = functions_in_symbols()
    layer_of = layers.layer_function()
    addresses = set()  # symbol_addrs.txt also tags labels and data as functions: it only gives a size
    for name in ("matched", "draft", "blocker", "inline", "wall"):
        addresses |= set(sources[name])
    registry = {}
    for address in sorted(addresses):
        found = {name: sources[name].get(address) for name in sources}
        if found["matched"]:
            state = "matched"
        elif found["blocker"] or (found["wall"] and found["wall"]["kind"] == "hard"):
            state = "blocker"  # a hard row of function_status.tsv is permanent too (a fragment, or code classify_blockers does not tag)
        elif found["wall"]:
            state = "wall"
        elif found["draft"]:
            state = "draft"
        else:
            state = "asm"
        named = next((found[n]["name"] for n in ("matched", "draft", "blocker", "inline", "wall") if found[n]), "")
        size = next((found[n]["size"] for n in ("matched", "draft", "blocker", "inline") if found[n] and found[n].get("size")), "")
        if not size and address in symbols:
            size = str(symbols[address])
        wall = found["wall"]
        registry[address] = {
            "address": f"0x{address:06X}",
            "name": named,
            "size": str(int(size, 0)) if size else "",
            "state": state,
            "file": (found["matched"] or found["draft"] or {}).get("file", ""),
            "score": found["draft"]["score"] if found["draft"] else ("0" if found["matched"] else ""),
            "blocker": found["blocker"]["kind"] if found["blocker"] else (f"hard/{wall['class']}" if wall and wall["kind"] == "hard" else ""),
            "inline": found["inline"]["kind"] if found["inline"] else "",
            "wall": f"{wall['kind']}/{wall['class']}" if wall else "",
            "pal": found["pal"]["pair"] if found["pal"] else "",
            "layer": layer_of(address),
        }
    return registry


def problems(sources, registry):
    """Contradictions between the sources, one line each."""
    found = []
    matched, draft, blocker, wall = (sources[n] for n in ("matched", "draft", "blocker", "wall"))
    for address in sorted(set(matched) & set(draft)):
        found.append(f"0x{address:06X} {matched[address]['name']}: matched in src/MANIFEST.tsv and still a draft in nonmatching/MANIFEST.tsv")
    for address in sorted(set(matched) & set(blocker)):
        found.append(f"0x{address:06X} {matched[address]['name']}: matched and a permanent blocker ({blocker[address]['kind']})")
    for address in sorted(set(matched) & set(wall)):
        found.append(f"0x{address:06X} {matched[address]['name']}: matched and still a row of function_status.tsv")
    for address in sorted(set(blocker) & set(wall)):
        row = wall[address]
        if row["kind"] != "hard":
            found.append(f"0x{address:06X} {row['name']}: a {row['kind']} wall and a permanent blocker ({blocker[address]['kind']}) at once")
    for address, row in sorted(draft.items()):
        if not os.path.exists(path("nonmatching", row["file"])):
            found.append(f"0x{address:06X} {row['name']}: nonmatching/{row['file']} is not on disk")
        if not row["score"].isdigit():
            found.append(f"0x{address:06X} {row['name']}: draft score {row['score']!r} is not a number")
    for address, row in sorted(matched.items()):
        if not os.path.exists(path("src", row["file"])):
            found.append(f"0x{address:06X} {row['name']}: src/{row['file']} is not on disk")
    pal = sources["pal"]
    for address in sorted(set(matched) - set(pal)):
        found.append(f"0x{address:06X} {matched[address]['name']}: matched but has no row in config/eu/c_status.tsv")
    for address in sorted(set(pal) - set(matched)):
        found.append(f"0x{address:06X} {pal[address]['name']}: has a row in config/eu/c_status.tsv but is not matched")
    names = ("matched", "draft", "blocker", "inline", "wall")
    for address in sorted(registry):
        seen = {unmangled(sources[n][address]["name"]) for n in names if address in sources[n]}
        if len(seen) > 1:
            found.append(f"0x{address:06X}: the sources name it differently: {', '.join(sorted(seen))}")
        sizes = set()
        # inline_functions.tsv counts the function's trailing delay-slot word too (4 bytes more): not compared
        for n in ("matched", "draft", "blocker"):
            row = sources[n].get(address)
            if row and row.get("size"):
                sizes.add(int(row["size"], 0))
        if len(sizes) > 1:
            found.append(f"0x{address:06X} {registry[address]['name']}: the sources give different sizes: {sorted(sizes)}")
    committed = len(found)
    # the local tables, when this machine has them: warnings, CI has none of them
    for address, row in sorted(sources["local"].items()):
        state = registry.get(address, {}).get("state")
        if state is None:
            continue
        status = row["status"]
        if status == "matched" and state != "matched":
            found.append(f"0x{address:06X} {row['name']}: functions.tsv says matched, the committed tables say {state}")
        elif state == "matched" and status != "matched":
            found.append(f"0x{address:06X} {row['name']}: matched in src/MANIFEST.tsv, functions.tsv says {status}")
        if address in draft and row["best"].isdigit() and row["best"] != draft[address]["score"]:
            found.append(f"0x{address:06X} {row['name']}: best {row['best']} in functions.tsv, score {draft[address]['score']} in nonmatching/MANIFEST.tsv")
    for address, row in sorted(sources["history"].items()):
        if address in draft and row["best"].isdigit() and int(row["best"]) > int(draft[address]["score"] or 0) and state_of(registry, address) == "draft":
            found.append(f"0x{address:06X} {draft[address]['name']}: history best {row['best']} is worse than the draft score {draft[address]['score']}")
    return found[:committed], found[committed:]


def unmangled(name):
    """A g++ 2.95 mangled name without its argument part (Foo__FP2JT is Foo): the tables hold either."""
    return re.sub(r"__[A-Z0-9].*$", "", name) if re.search(r"[a-z0-9]__[A-Z0-9]", name) else name


def state_of(registry, address):
    return registry.get(address, {}).get("state")


def render(registry):
    lines = ["\t".join(COLUMNS)]
    for address in sorted(registry):
        lines.append("\t".join(registry[address][c] for c in COLUMNS))
    return "\n".join(lines) + "\n"


def main(argv):
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("--write", action="store_true", help="write config/matching/function_registry.tsv")
    parser.add_argument("--check", action="store_true", help="exit 1 on a contradiction or a stale view")
    parser.add_argument("--report", action="store_true", help="print the contradictions, exit 0")
    arguments = parser.parse_args(argv)
    sources = load()
    registry = derive(sources)
    text = render(registry)
    found, local = problems(sources, registry)
    counts = {}
    for row in registry.values():
        counts[row["state"]] = counts.get(row["state"], 0) + 1
    print(f"registry: {len(registry)} functions: " + ", ".join(f"{n} {counts[n]}" for n in sorted(counts)))
    if arguments.write:
        with open(OUT, "w", encoding="utf-8", newline="") as handle:
            handle.write(text)
        print(f"wrote {os.path.relpath(OUT, ROOT)}")
    if arguments.check and not arguments.write:
        current = ""
        if os.path.exists(OUT):
            with open(OUT, encoding="utf-8") as handle:
                current = handle.read()
        if current != text:
            found.append("config/matching/function_registry.tsv is stale: run `python3 scripts/function_registry.py --write`")
    for line in found:
        print(f"function_registry: {line}")
    for line in local:
        print(f"function_registry: warning (local table): {line}")
    print(f"function_registry: {len(found)} problem(s), {len(local)} local warning(s)")
    return 1 if (arguments.check and found) else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
