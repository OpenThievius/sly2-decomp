#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""check_host_syntax.py [--headers] [--sources] [--write] [--jobs N]: what a host compiler (clang, 64-bit, no `__mips__`) says about our headers and sources.

A port compiles `include/` and `src/` for a host that is not the PS2: no `__mips__`, 64-bit pointers. This checks that without building anything
(`clang -fsyntax-only`, first error only) and reports what stops it. Report only: nothing here changes what the PS2 build compiles
(docs/PORTING.md, ROADMAP item 7; the porting team's request of 2026-11-29).

  --headers   every include/*.h on its own (`#include "x.h"` alone), so a header that does not include what it uses is found. A header in
              HEADERS_NOT_HOST is expected to fail (a C view of a C++ header, a file of MIPS inline assembly) and is not counted.
              Exits 1 when another header fails: this is the blocking half, run by `make check`.
  --sources   every src/ source, first error each. With --write the result goes to config/us/host_syntax.tsv (path, status, first
              error): the baseline a port reads, re-made after a change that touches many sources. Without --write it prints the
              counts per kind of error and exits 0. The sources keep failing on MIPS inline assembly and pointer casts: those are the
              port's to replace, never ours to change (they would move matched bytes).

Needs clang on PATH; with none the check says so and exits 0."""
import argparse
import concurrent.futures
import os
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
TABLE = os.path.join(ROOT, 'config', 'us', 'host_syntax.tsv')
# Headers that cannot compile on a host by design: the C views say so with an #error, the helper headers hold MIPS and VU0 inline assembly.
HEADERS_NOT_HOST = {
    'ambview.h', 'bentleyview.h', 'blipview.h', 'guardview.h', 'jtview.h', 'slyview.h', 'soview.h', 'swview.h',
    'ps2inline.h', 'vu0inline.h', 'vu0class.h',
}
SKIPPED_DIRECTORIES = ('src/data/', 'src/rodata/')  # generated data tables: no code
FLAGS = ['-fsyntax-only', '-w', '-ferror-limit=1', '-I', 'include', '-I', 'data/matching/include']


def clang():
    return shutil.which('clang') or shutil.which('clang++')


def first_error(command, text=None):
    """The first `error:` line of a clang run, cut to what a person reads, or '' when it compiled."""
    run = subprocess.run(command, cwd=ROOT, input=text, capture_output=True, text=True)
    for line in run.stderr.splitlines():
        match = re.search(r'error: (.*)', line)
        if match:
            return re.sub(r'\d{6,}', 'N', match.group(1))[:110]
    return '' if run.returncode == 0 else 'compiler failed'


def check_header(name):
    return name, first_error([clang(), '-x', 'c++', '-std=gnu++98'] + FLAGS + ['-'], '#include "%s"\n' % name)


def check_source(path):
    language = ['-x', 'c', '-std=gnu99'] if path.endswith('.c') else ['-x', 'c++', '-std=gnu++98']
    return path, first_error([clang()] + language + FLAGS + ['-include', 'types.h', path])


def sources():
    found = []
    for directory, _, names in os.walk(os.path.join(ROOT, 'src')):
        for name in names:
            if name.endswith(('.c', '.cpp')):
                path = os.path.relpath(os.path.join(directory, name), ROOT)
                if not path.startswith(SKIPPED_DIRECTORIES):
                    found.append(path)
    return sorted(found)


def kind(message):
    """A short class of an error message, for the counts."""
    return re.sub(r"'[^']*'", "'X'", message)[:60]


def run_all(function, items, jobs):
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
        return sorted(pool.map(function, items))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--headers', action='store_true')
    parser.add_argument('--sources', action='store_true')
    parser.add_argument('--write', action='store_true')
    parser.add_argument('--jobs', type=int, default=os.cpu_count() or 4)
    arguments = parser.parse_args()
    if not (arguments.headers or arguments.sources):
        parser.error('say --headers, --sources or both')
    if not clang():
        print('check_host_syntax: no clang on PATH, nothing checked')
        return 0
    status = 0
    if arguments.headers:
        names = sorted(name for name in os.listdir(os.path.join(ROOT, 'include')) if name.endswith('.h') and name not in HEADERS_NOT_HOST)
        failed = [(name, message) for name, message in run_all(check_header, names, arguments.jobs) if message]
        for name, message in failed:
            print(f'include/{name}: does not compile on its own on a host: {message}')
        print(f'host headers: {len(names) - len(failed)} of {len(names)} compile alone ({len(HEADERS_NOT_HOST)} expected not to)')
        status = 1 if failed else 0
    if arguments.sources:
        results = run_all(check_source, sources(), arguments.jobs)
        failed = [(path, message) for path, message in results if message]
        counts = {}
        for _, message in failed:
            counts[kind(message)] = counts.get(kind(message), 0) + 1
        print(f'host sources: {len(results) - len(failed)} of {len(results)} compile on a host (first error only)')
        for message, count in sorted(counts.items(), key=lambda item: -item[1])[:12]:
            print(f'  {count:5d}  {message}')
        if arguments.write:
            with open(TABLE, 'w', encoding='utf-8', newline='') as out:
                out.write('path\tstatus\tfirst_error\n')
                for path, message in results:
                    out.write(f'{path}\t{"fail" if message else "ok"}\t{message}\n')
            print(f'written: {os.path.relpath(TABLE, ROOT)}')
    return status


if __name__ == '__main__':
    sys.exit(main())
