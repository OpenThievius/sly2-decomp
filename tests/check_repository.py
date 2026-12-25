# SPDX-License-Identifier: GPL-3.0-or-later
"""The pre-commit check: no game data or proprietary material, licence headers present.

    python3 tests/check_repository.py

CI runs it on every pull request. It looks at what git would commit (tracked files and untracked ones that are not ignored), and
needs no disc and no compiler.

1. scripts/proprietary.py: no binaries, disc images, game data, generated assembly, toolchains, Sony SDK headers or banners.
2. Every source file starts with the GPL-3.0-or-later SPDX line (a file that keeps code from sly1-decomp, same maintainers, AGPL-3.0, may
   start with the AGPL-3.0-or-later line and name sly1-decomp in its first lines: AGENTS.md "Rules", THIRD_PARTY_NOTICES.md).
3. LICENSE is the GNU General Public License.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'scripts'))
sys.path.insert(0, str(ROOT / 'scripts' / 'matching'))
import proprietary  # noqa: E402
import check_source  # noqa: E402

INLINE_HEADERS = {'ps2inline.h', 'vu0inline.h', 'vu0class.h', 'asmlabel.h', 'microprograms.h'}  # asmlabel.h: SLY2_ASM_LABEL renames a symbol, it emits no instruction
# VU0 microprogram interface helpers (ruled 2026-12-23): the one header that may name fixed $vf registers
MICROPROGRAM_HEADER = 'microprograms.h'
REGISTER_VARIABLE = re.compile(r'\bregister\b[^;]*\basm\b\s*\(')
MICROPROGRAM_VOLATILE = re.compile(r'"(vcallms 0x[0-9a-f]+|vnop|cfc2\.i (\$0|%0), \$vi0)"')

FENCE_HELPERS = re.compile(r'\b(?:SchedulingBarrier\s*\(|REGISTER_FENCE(?:_FLOAT)?\s*\()')
FENCE_OK = re.compile(r'//\s*fence-ok:\s*\S')
FENCE_PILOT_CAP = 2  # sources that may use the scheduling helpers: the pilot closed at two on 2026-11-30 (docs/toolchain/fence-search.md "Review")
# the save-data member helper (AGENTS.md, Theo 2026-12-10): `// this-ok: <what it fixes>` only on a member function's declaration inside SAVEDATA
THIS_OK = re.compile(r'//\s*this-ok:')
THIS_OK_DECLARATION = re.compile(r'^\s*inline\s+void\s+Set\w+\s*\(\s*SAVEPATH\s*\*[^;{}]*\)\s*;\s*//\s*this-ok:\s*\S')
THIS_OK_CLASS = re.compile(r'typedef struct SAVEDATA \{.*?\} SAVEDATA;', re.S)

SPDX = 'SPDX-License-Identifier: GPL-3.0-or-later'
SPDX_AGPL = 'SPDX-License-Identifier: AGPL-3.0-or-later'
AGPL_ORIGIN = 'sly1-decomp'
NEEDS_SPDX = {'.py', '.sh', '.c', '.cpp', '.h', '.hpp', '.s', '.inc', '.ld'}
# Reconstructed game code (src/, nonmatching/) and the data-like generated headers carry no tool header.
EXEMPT = ('src/', 'nonmatching/', 'include/', 'data/', 'config/')


def main():
    errors = proprietary.scan(ROOT)
    for relative in proprietary.tracked(ROOT):
        path = ROOT / relative
        if relative.startswith(EXEMPT) or path.suffix not in NEEDS_SPDX:
            continue
        head = path.read_text(encoding='utf-8', errors='replace')[:400]
        if SPDX not in head and not (SPDX_AGPL in head and AGPL_ORIGIN in head):
            errors.append(f"{relative}: no '{SPDX}' line at the top")
    # game data defined in source (config/us/data_files.tsv): the marker on every definition, no dump in bytes or plain words
    # (docs/contributing/exceptions.md "Game data defined in source")
    data_list = ROOT / 'config' / 'us' / 'data_files.tsv'
    for line in (data_list.read_text(encoding='utf-8').splitlines()[1:] if data_list.exists() else []):
        source = 'src/' + line.split('\t')[2]
        for number, kind, message in check_source.data_definitions((ROOT / source).read_text(encoding='utf-8')):
            if kind == 'banned':
                errors.append(f'{source}:{number}: {message}')
    # inline asm in include/ (docs/build/inline-asm-helpers.md, ruled 2026-11-11): only the shared helper headers, no "memory"
    # clobber, and volatile only on a barrier (sync, ei, or the empty SchedulingBarrier of the 2026-11-30 pilot), the one named exception, sqrt.s, a COP0 register read, mfc0, or a $gp access, $28 (AGENTS.md;
    # docs/contributing/exceptions.md, 2026-11-30)
    for header in sorted((ROOT / 'include').glob('*.h')):
        text = header.read_text(encoding='utf-8')
        for number, line in enumerate(text.split('\n'), 1):
            code = line.split('//')[0]
            if not re.search(r'\basm\b\s*(volatile\s*)?\(', code):
                continue
            where = f'include/{header.name}:{number}'
            if REGISTER_VARIABLE.search(code):
                if header.name != MICROPROGRAM_HEADER:
                    errors.append(f'{where}: a register variable outside include/{MICROPROGRAM_HEADER}')
                continue
            if header.name not in INLINE_HEADERS:
                errors.append(f'{where}: inline asm outside {" and ".join(sorted(INLINE_HEADERS))}')
            if '"memory"' in code and '$28' not in code:  # $gp helpers only (2026-11-30)
                errors.append(f'{where}: a "memory" clobber outside the $gp helpers (a barrier the ruling does not allow)')
            # the TLB Wired write of func_0023B3A8 (ruled 2026-12-25): the hardware register must be written in program order
            # the thread context stores of func_002355E0 (ruled 2026-12-25): memory the kernel reads, written in program order
            # the VPU status read, cfc2.ni of $vi29 only (ruled 2026-12-23): hardware changes it
            if re.search(r'\basm\s+volatile\b', code) and not re.search(r'"\s*(sync|ei|sqrt\.s|mfc0)\b|"cfc2\.ni %0, \$vi29"|"mtc0 %z0, \$6\\n\\tsync\.p"|"sq \$0, %1\(%0\)"|"lw \$8, %1\(%0\)\\n\\tsd \$8|"sll \$8, %2, 0|\$28|\(\s*""\s*\)', code) \
                    and not (header.name == MICROPROGRAM_HEADER and MICROPROGRAM_VOLATILE.search(code)):
                errors.append(f'{where}: volatile asm that is not a barrier, a COP0 or VPU status read or a $gp access (sync, ei, mfc0, $vi29, $28)')
    # scheduling helpers (pilot of 2026-11-30): every use says what it fixes, and only FENCE_PILOT_CAP sources use them
    users = []
    for source in sorted((ROOT / 'src').rglob('*')):
        if source.suffix not in ('.c', '.cpp'):
            continue
        used = False
        for number, line in enumerate(source.read_text(encoding='utf-8', errors='replace').split('\n'), 1):
            if FENCE_HELPERS.search(line.split('//')[0]):
                used = True
                if not FENCE_OK.search(line):
                    errors.append(f'{source.relative_to(ROOT)}:{number}: a scheduling helper without `// fence-ok: <what it fixes>` on the line')
        if used:
            users.append(source.relative_to(ROOT))
    if len(users) > FENCE_PILOT_CAP:
        errors.append(f'{len(users)} sources use the scheduling helpers, more than the {FENCE_PILOT_CAP} the closed pilot allows: a new use needs a new ruling')
    # the save-data member helper: a `this-ok` marker sits on a member declaration of SAVEDATA (include/memcard.h) and nowhere else
    for source in sorted(list((ROOT / 'include').glob('*.h')) + [path for path in (ROOT / 'src').rglob('*') if path.suffix in ('.c', '.cpp', '.h')]):
        text = source.read_text(encoding='utf-8', errors='replace')
        if not THIS_OK.search(text):
            continue
        relative = str(source.relative_to(ROOT))
        found = THIS_OK_CLASS.search(text) if relative == 'include/memcard.h' else None
        first = text.count('\n', 0, found.start()) + 1 if found else 0
        last = text.count('\n', 0, found.end()) + 1 if found else 0
        for number, line in enumerate(text.split('\n'), 1):
            if THIS_OK.search(line) and not (first <= number <= last and THIS_OK_DECLARATION.match(line)):
                errors.append(f'{relative}:{number}: a `this-ok` marker that is not on a member declaration of SAVEDATA (include/memcard.h)')
    # config/us/host_aliases.tsv is derived from src/MANIFEST.tsv (scripts/host_aliases.py): it must be current
    if subprocess.run([sys.executable, '-I', str(ROOT / 'scripts' / 'host_aliases.py'), '--check']).returncode:
        errors.append('config/us/host_aliases.tsv is not current: run python3 scripts/host_aliases.py (make host-aliases)')
    if 'GNU GENERAL PUBLIC LICENSE' not in (ROOT / 'LICENSE').read_text(encoding='utf-8')[:200].upper():
        errors.append('LICENSE: not the GNU General Public License')
    for error in errors:
        print('error: ' + error)
    print('%s: %d problem(s)' % ('FAIL' if errors else 'ok', len(errors)))
    return 1 if errors else 0


if __name__ == '__main__':
    sys.exit(main())
