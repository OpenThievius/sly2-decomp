#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""check_source.py FILE... : everything AGENTS.md and docs/contributing/code-cleanup.md ask of a matched source, checked on a file before it is
a match: the constructs AGENTS.md bans (inline asm, register pins, `volatile` on ordinary data: record.py `scan`), the cleanup rules
(raw `M2C_UNK`/`M2C_FIELD` offsets, `/* Error` comments, m2c temporary names, tabs, trailing whitespace: check_cleanup.py `LINE_RULES`)
and a padding local (a variable named scratch, junk, dummy, unused or spill declared in a function, not in a struct, that nothing uses).

Prints `file:line: kind: what` for every hit and `ok: FILE` for a clean one; exit 1 when any file has a hit. A worker runs it before
it says EXACT, and record.py runs the same checks before it registers a match, so no rule is first met after a landing.
`kind` is `banned` (the source can never match as written: it goes to data/matching/asm-archive) or `cleanup` (it can match once the
code is rewritten: it goes to data/matching/cleanup-pending). It is a heuristic for the padding local: read the hit."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..'))
import check_cleanup  # noqa: E402
import record  # noqa: E402

PADDING_NAME = re.compile(r'\b(?:scratch|junk|dummy|unused|spill)\w*\s*(?:\[|;|=)')
SCALAR_TYPES = re.compile(r'\s*(?:(?:unsigned|signed|const|volatile)\s+)*(?:int|char|short|long|float|double|bool|[su](?:8|16|32|64)|f(?:32|64))\b')
TYPE_HEAD = re.compile(r'\b(?:struct|union|class|enum)\b')
LINKAGE = re.compile(r'extern\s*"C(?:\+\+)?"\s*$')


def strip_comments(text):
    """The text with comments blanked, keeping every newline so line numbers stay right."""
    text = re.sub(r'/\*.*?\*/', lambda match: re.sub(r'[^\n]', ' ', match.group(0)), text, flags=re.DOTALL)
    return re.sub(r'//[^\n]*', '', text)


DECLARATION = re.compile(r'\s*(?:(?:unsigned|signed|const|static|struct)\s+)*\w[\w:<>*&\s]*?\s+\**(\w+)\s*(?:\[|;|=)')


def padding_locals(text):
    """[(line number, line)] of locals inside a function body that nothing uses (not in a struct, union or class): a declaration whose name
    appears nowhere else, or only in a `(void)name;` cast, is a frame filler when its name says so (scratch, junk, dummy, unused, spill) or
    when it is an array or a scalar, whatever its name (`int dead[2];`, `int reserved[2]; (void)reserved;`). A local of a named struct type that
    nothing uses is allowed: AGENTS.md accepts an unused local only as a type the original plausibly declared, which retail's frame shows."""
    clean = strip_comments(text)
    found, stack, head = [], [], ''
    for number, line in enumerate(clean.split('\n'), 1):
        if line.lstrip().startswith('#'):  # a preprocessor line is not part of the next declaration's head
            continue
        match = DECLARATION.match(line)
        if stack and stack[-1] == 'block' and match and '(' not in line.split('=', 1)[-1] and (PADDING_NAME.search(line) or '[' in line or SCALAR_TYPES.match(line)):
            name = match.group(1)
            uses = len(re.findall(r'\b%s\b' % re.escape(name), clean)) - len(re.findall(r'\(void\)\s*%s\b' % re.escape(name), clean))
            if uses <= 1:
                found.append((number, line.strip()[:100]))
        for character in line:
            if character == '{':
                stack.append('linkage' if LINKAGE.search(head) else 'type' if TYPE_HEAD.search(head) and '(' not in head else 'block')
                head = ''
            elif character == '}':
                if stack:
                    stack.pop()
                head = ''
            elif character == ';':
                head = ''
            else:
                head += character
        head += ' '
    return found


BYTE_DUMP_LIMIT = 64  # a byte-sized array longer than this is a dump of retail's bytes, not typed data: docs/contributing/exceptions.md "Game data defined in source"
ELEMENT_SIZES = {'char': 1, 'u8': 1, 's8': 1, 'short': 2, 'u16': 2, 's16': 2, 'int': 4, 'float': 4, 'u32': 4, 's32': 4, 'f32': 4, 'long': 8, 'double': 8, 'u64': 8, 's64': 8, 'f64': 8}
DATA_DEFINITION = re.compile(r'^\s*(?:static\s+)?(?:(?:const|unsigned|signed)\s+)*(\w+)\s+(\w+)\s*(?:\[\s*(\w*)\s*\])?\s*=\s*(.*)$', re.DOTALL)
DATA_OK = re.compile(r'data-ok:\s*\S')
WORD_ARRAY_LIMIT = 64  # a plain integer word array longer than this needs its type from a reader: docs/contributing/exceptions.md "Game data defined in source"
PLAIN_WORDS = {'int', 'u32', 's32'}  # `unsigned int` and `signed int` reach here as `int`
TYPED_FROM = re.compile(r'data-ok:\s*typed from\s+\S')
VERIFIED_TABLE = re.compile(r'data-ok:\s*verified table:\s*\S')  # a byte table the original wrote as a literal and a test proves against its rule (docs/contributing/exceptions.md)
ZERO_BUFFER = re.compile(r'data-ok:\s*zero buffer\b')  # a zeroed buffer no reader indexes (ruled 2026-11-28): allowed only with an all-zero initializer
ZERO_INITIALIZER = re.compile(r'^\s*(?:\{\s*(?:0[uUlL]*\s*)?\}|0[uUlL]*)\s*;?\s*$')


def initializer_count(initializer):
    """How many top-level elements a brace initializer lists (a scalar initializer is one)."""
    body = initializer.strip().rstrip(';').strip()
    if not body.startswith('{'):
        return 1
    depth, count, started = 0, 0, False
    for character in body[1:-1] if body.endswith('}') else body[1:]:
        if character in '{(':
            depth += 1
        elif character in '})':
            depth -= 1
        elif character == ',' and depth == 0:
            count += started
            started = False
        elif not character.isspace():
            started = True
    return count + started


def data_definitions(text):
    """[(line number, kind, message)] for a global defined with an initializer (`float g_x = 1.5f;`, `const int tbl[3] = {1, 2, 3};`) at file or
    `extern "C"` level (a `static` constant is ordinary source, like the libm constants of src/sdk, not data another file could reach). A global is
    defined in C only where its initial value reproduces retail's bytes at its address (`make elf` proves that); docs/contributing/exceptions.md
    ("Game data defined in source") allows it, and each definition carries `// data-ok: <reason>` on its first line or the line above. A definition
    without the marker, or a byte-sized array (`char`, `u8`, `s8`) of more than BYTE_DUMP_LIMIT elements (a dump, not typed data), is banned:
    the source can never match as written. A plain integer word array (`int`, `unsigned int`, `u32`, `s32`) of more than WORD_ARRAY_LIMIT elements
    is banned too unless its marker names the code that shows the type (`// data-ok: typed from <reader>`): without one it is a dump in words.
    The one other marker such an array may carry is `// data-ok: zero buffer` (ruled 2026-11-28), and only with an all-zero initializer (`{0}`, `{}`
    or `0`): a zeroed buffer no reader indexes, defined over its whole range. A byte array over the limit stays banned whatever its marker.
    An `extern` declaration with an initializer is a definition (the form a `const` global takes to keep external linkage in C++)."""
    lines = text.split('\n')
    clean = strip_comments(text).split('\n')
    found, stack, head, number = [], [], '', 0
    statement, start = '', 0
    while number < len(clean):
        line = clean[number]
        number += 1
        top = all(entry == 'linkage' for entry in stack)
        if re.match(r'\s*extern\s+(?!"C)(?!.*\bstruct\b)', line) and '=' in line:
            line = re.sub(r'^(\s*)extern\s+', r'\1', line, count=1)
        if top and not statement and line.strip() and not line.lstrip().startswith(('#', 'static', 'extern', 'typedef', 'struct', 'union', 'class', 'enum', 'template')):
            before = line.split('=', 1)[0]
            if '=' in line and '(' not in before and DATA_DEFINITION.match(line):
                statement, start = '', number
                joined = line
                index = number
                while ';' not in joined and index < len(clean):
                    joined += ' ' + clean[index].strip()
                    index += 1
                match = DATA_DEFINITION.match(joined)
                marker = DATA_OK.search(lines[start - 1]) or (start > 1 and DATA_OK.search(lines[start - 2]))
                if match:
                    type_name, name, length, initializer = match.groups()
                    size = ELEMENT_SIZES.get(type_name)
                    elements = (int(length) if length and length.isdigit() else initializer_count(initializer)) if length is not None else 1
                    if not marker:
                        found.append((start, 'banned', f'data definition without `// data-ok: <reason>`: {name}'))
                    elif size == 1 and elements > BYTE_DUMP_LIMIT and not initializer.lstrip().startswith('"') and not (
                            VERIFIED_TABLE.search(lines[start - 1]) or (start > 1 and VERIFIED_TABLE.search(lines[start - 2]))):  # a string literal is typed
                        found.append((start, 'banned', f'byte array of {elements} elements, over the {BYTE_DUMP_LIMIT}-element limit (a dump, not typed data): {name}'))
                    elif type_name in PLAIN_WORDS and length is not None and elements > WORD_ARRAY_LIMIT and not (
                            TYPED_FROM.search(lines[start - 1]) or (start > 1 and TYPED_FROM.search(lines[start - 2]))):
                        zero_marker = ZERO_BUFFER.search(lines[start - 1]) or (start > 1 and ZERO_BUFFER.search(lines[start - 2]))
                        if not zero_marker:
                            found.append((start, 'banned', f'plain word array of {elements} elements, over the {WORD_ARRAY_LIMIT}-element limit, with no '
                                                           f'`// data-ok: typed from <reader>` (a dump in words): {name}'))
                        elif not ZERO_INITIALIZER.match(initializer):
                            found.append((start, 'banned', f'`// data-ok: zero buffer` on a non-zero initializer (only `{{0}}`, `{{}}` or `0` qualify): {name}'))
                number = max(number, index)
                line = ''
        for character in line:
            if character == '{':
                stack.append('linkage' if LINKAGE.search(head) else 'type' if TYPE_HEAD.search(head) and '(' not in head else 'block')
                head = ''
            elif character == '}':
                if stack:
                    stack.pop()
                head = ''
            elif character == ';':
                head = ''
            else:
                head += character
        head += ' '
    return found


FENCE_HELPERS = re.compile(r'\b(?:SchedulingBarrier\s*\(|REGISTER_FENCE(?:_FLOAT)?\s*\()')  # the scheduling helpers of the 2026-11-30 pilot (include/ps2inline.h)
FENCE_OK = re.compile(r'//\s*fence-ok:\s*\S')


ZERO_LOCAL = re.compile(r'\b(?:int|char|short|long|bool|[su](?:8|16|32|64))\s+(\w+)\s*=\s*(?:0|false)\s*;')


def dead_blocks(text):
    """[(line number, line)] of `if (flag)` tests on a local that is set to zero and never changed: code that never runs, written so the compiler
    sees it (wave R1's 0x13DA18 reached 0 with thirty dead reads behind one, and no other check saw it)."""
    clean = strip_comments(text)
    found = []
    marked = {number for number, line in enumerate(text.split('\n'), 1) if record.STEER_OK.search(line)}  # the steered tier (ruled 2026-12-25)
    for start, end in function_body_spans(clean):
        body = clean[start:end]
        for match in ZERO_LOCAL.finditer(body):
            name = re.escape(match.group(1))
            rest = body[:match.start()] + body[match.end():]
            if re.search(r'\b%s\s*(?:[-+*/|&^%%]=|<<=|>>=|=(?!=)|\+\+|--)|(?:\+\+|--)\s*%s\b|(?<!&)&\s*%s\b|>>\s*%s\b' % ((name,) * 4), rest):
                continue
            for test in re.finditer(r'\bif\s*\(\s*%s\s*(?:!=\s*0\s*)?\)' % name, body):
                number = clean.count('\n', 0, start + test.start()) + 1
                if number not in marked:
                    found.append((number, clean.split('\n')[number - 1].strip()[:100]))
    return found


def problems(text):
    """[(line number, kind, message)] of everything wrong with a source; kind is `banned` or `cleanup`."""
    found = [(number, 'banned', what) for number, what, _ in record.scan(text)]
    for number, line in enumerate(text.split('\n'), 1):
        for pattern, message in check_cleanup.LINE_RULES:
            if pattern.search(line):
                found.append((number, 'cleanup', message.split(':')[0]))
    for number, line in enumerate(text.split('\n'), 1):
        if FENCE_HELPERS.search(line.split('//')[0]) and not FENCE_OK.search(line):
            found.append((number, 'cleanup', 'a scheduling helper without `// fence-ok: <what it fixes>` on the line'))
    found += [(number, 'cleanup', f'padding local: {line}') for number, line in padding_locals(text)]
    found += data_definitions(text)
    found += [(number, 'banned', f'block behind a local that is always zero: {line}') for number, line in dead_blocks(text)]
    return sorted(found)


def destination(found):
    """The folder under data/matching a source with these problems is parked in: asm-archive when anything is banned, else cleanup-pending."""
    return 'asm-archive' if any(kind == 'banned' for _, kind, _ in found) else 'cleanup-pending'


GLOBAL_ADDRESS_LOCAL = re.compile(r'^\s+(?:const\s+)?(?:struct\s+)?\w+\s*\*\s*(\w+)\s*=\s*&\s*(\w+)\s*;')


def global_address_locals(text):
    """[(line number, line)] of locals that hold the address of a global the source declares `extern` (`GSR *gs = &D_002DEB80;`). AGENTS.md bans
    a local whose only purpose is to keep a global's address in a register so its constant does not fold; a pointer that names the object
    for readable code looks the same, so this is a warning for the reader, never a ban (PauseMenu_AdjustOption, 2026-11-12)."""
    clean = strip_comments(text)
    externs = set(re.findall(r'\bextern\b[^;(]*?\b(\w+)\s*(?:\[[^\]]*\])?\s*;', clean))
    return [(number, line.strip()[:100]) for number, line in enumerate(clean.split('\n'), 1)
            if (match := GLOBAL_ADDRESS_LOCAL.match(line)) and match.group(2) in externs]


LITERAL_LOCAL = re.compile(r'^\s+(?:(?:unsigned|signed|const)\s+)*(?:int|char|short|long|float|double|[su](?:8|16|32|64)|f(?:32|64))\s+(\w+)\s*=\s*'
                           r'(-?(?:0[xX][0-9a-fA-F]+|\d+(?:\.\d*)?f?))\s*;')
CONSTANT_CONDITION = re.compile(r'\|\|\s*(?:1|true)\s*[)|&]|&&\s*(?:0|false)\s*[)|&]')


def literal_locals(text):
    """[(line number, line)] of locals set from a number once and never changed (no assignment, increment or address taken) that are used at least twice:
    a literal given its own name so that each use takes a register of its own. AGENTS.md allows a typed local bound to a value the code reads and then
    uses, not one that only holds a literal for a store or a compare to use (ClineWrap's `int newline = 10;`). A heuristic: a loop bound or a real
    named constant looks the same, so this is a warning, never a ban."""
    clean = strip_comments(text)
    found, stack, head = [], [], ''
    for number, line in enumerate(clean.split('\n'), 1):
        match = LITERAL_LOCAL.match(line)
        if stack and stack[-1] == 'block' and match:
            name = match.group(1)
            uses = len(re.findall(r'\b%s\b' % re.escape(name), clean)) - 1
            changed = re.search(r'\b%s\s*(?:[-+*/|&^]=|=(?!=)|\+\+|--)|(?:\+\+|--)\s*%s\b|&\s*%s\b' % ((re.escape(name),) * 3), clean.replace(line, '', 1))
            if uses >= 2 and not changed:
                found.append((number, line.strip()[:100]))
        for character in line:
            if character == '{':
                stack.append('linkage' if LINKAGE.search(head) else 'type' if TYPE_HEAD.search(head) and '(' not in head else 'block')
                head = ''
            elif character == '}':
                if stack:
                    stack.pop()
                head = ''
            elif character == ';':
                head = ''
            else:
                head += character
        head += ' '
    return found


AGGREGATE_DEFINITION = re.compile(r'\b(?:struct|class|union)\s+([A-Za-z_]\w*)\s*(?::[^{;]*)?\{')
PADDING_MEMBER = re.compile(r'^\s*(?:char|u8|s8|int|s32|u32|short|s16|u16)\s+(?:pad|padding)\w*\s*\[')
_shared_names = []


def shared_type_names():
    """The names of the aggregates defined in include/*.h (read once): a source that defines one of them again holds a local copy."""
    if not _shared_names:
        folder = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'include')
        names = set()
        for name in os.listdir(folder) if os.path.isdir(folder) else ():
            if name.endswith('.h'):
                with open(os.path.join(folder, name), encoding='utf-8', errors='ignore') as handle:
                    names.update(AGGREGATE_DEFINITION.findall(strip_comments(handle.read())))
        _shared_names.append(names)
    return _shared_names[0]


def local_shared_types(text):
    """[(line number, type name)]: aggregates this source defines that include/ already defines (AGENTS.md "Shared types over local ones": a
    local copy that also carries a padding member to size the frame is the banned padded type; a search that reaches 0 only with one has not
    matched: tsearch's score 0 of 0x1D54B8 did, with a 16-byte CRef against the real 8-byte one)."""
    shared = shared_type_names()
    found = []
    for number, line in enumerate(strip_comments(text).split('\n'), 1):
        for name in AGGREGATE_DEFINITION.findall(line):
            if name in shared:
                found.append((number, name))
    return found


def padding_members(text):
    """[(line number, line)]: members named pad* in a source's own structs (unused bytes that exist to place the next member or size a frame)."""
    return [(number, line.strip()) for number, line in enumerate(strip_comments(text).split('\n'), 1) if PADDING_MEMBER.match(line)]


LOCAL_STRUCT = re.compile(r'\b(?:struct|union)\s*[A-Za-z_]?\w*\s*\{')
FRAME_FILLER = re.compile(r'^(?:pad|padding|junk|scratch|dead|unused|unknown)\w*$', re.I)
MEMBER_NAME = re.compile(r'([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?::\s*\d+\s*)?$')


def function_body_spans(clean):
    """[(start, end)] of the outermost braces that open a function body: the text before the `{` ends with `)` (or `) const`)."""
    spans, stack = [], []
    for position, character in enumerate(clean):
        if character == '{':
            before = clean[:position].rstrip()
            opens_function = before.endswith(')') or before.endswith(') const')
            inside_function = any(is_function for _, is_function in stack)
            stack.append((position, opens_function and not inside_function))
        elif character == '}' and stack:
            start, is_function = stack.pop()
            if is_function:
                spans.append((start, position))
    return spans


def frame_padding_locals(text):
    """[(line number, member)]: filler members (pad*, junk*, scratch*, dead*, unused*, unknown*) of a struct defined inside a function body. The ruling of
    2026-12-11 (docs/contributing/exceptions.md "Frames"): a gap in retail's frame is an unused local the original declared, written as that
    local with a plausible type, never as a member that only places the next one. Real locals grouped in a struct are not named."""
    clean = strip_comments(text)
    spans = function_body_spans(clean)
    found = []
    for match in LOCAL_STRUCT.finditer(clean):
        if not any(start < match.start() < end for start, end in spans):
            continue
        level, position = 1, match.end()
        while position < len(clean) and level:
            level += {'{': 1, '}': -1}.get(clean[position], 0)
            position += 1
        body = clean[match.end():position - 1]
        body = re.sub(r'\{[^{}]*\}', ' ', body)  # a nested aggregate's own members are reported by its own match
        for declaration in body.split(';'):
            name = MEMBER_NAME.search(declaration.strip())
            if name and FRAME_FILLER.match(name.group(1)) and len(declaration.split()) > 1:
                found.append((clean.count('\n', 0, match.start()) + 1, ' '.join(declaration.split())[:60]))
    return found


def review(text):
    """[(line number, 'review', message)]: what the rules do not ban but a person should read before a rewrite is adopted (a literal-holding local, a
    constant-true condition). Kept apart from `problems`: record.py parks a source that has a problem, and these are warnings. A lint for a callee
    declared with an argument it does not have was tried (callee_sigs `params` against the declaration) and dropped: it fired on 19% of the matched
    sources, because a callee may ignore an argument its callers still pass. That check needs retail's call sites, not the callee's code."""
    found = [(number, 'review', f'literal local: {line}') for number, line in literal_locals(text)]
    found += [(number, 'review', f'a local copy of the shared type {name} (include/ defines it)') for number, name in local_shared_types(text)]
    found += [(number, 'review', f'padding member: {line[:80]}') for number, line in padding_members(text)]
    reported = {number for number, kind, message in found if message.startswith('padding member')}
    found += [(number, 'review', f'frame filler in a local struct (write the unused local instead): {member}')
              for number, member in frame_padding_locals(text) if number not in reported]
    for number, line in enumerate(strip_comments(text).split('\n'), 1):
        if CONSTANT_CONDITION.search(line):
            found.append((number, 'review', f'constant condition: {line.strip()[:100]}'))
    return sorted(found)


def main():
    paths = [argument for argument in sys.argv[1:] if not argument.startswith('-')]
    if not paths:
        sys.exit('usage: check_source.py [--review] FILE...   (--review also prints the warnings of `review`; they never fail the check)')
    failed = False
    for path in paths:
        with open(path, encoding='utf-8') as handle:
            text = handle.read()
        found = problems(text)
        if '--review' in sys.argv:
            for number, kind, message in review(text):
                print(f'{path}:{number}: {kind}: {message}')
        if found:
            failed = True
            for number, kind, message in found:
                print(f'{path}:{number}: {kind}: {message}')
        else:
            print(f'ok: {path}')
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
