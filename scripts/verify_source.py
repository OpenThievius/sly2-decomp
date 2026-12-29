#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""What the compiler reads of a source, for scripts/verify_change.py: the text without what no compiler sees (comments, spacing), and the
places where a line number or a literal's spacing is data. A wrong answer here hides a change, so every doubt counts as a difference."""
import os
import re

# a comment or a literal, whichever starts first: a `/*` inside a // comment or a string opens nothing
COMMENT_OR_LITERAL = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)


def without_comments(text):
    """The source with splices joined and each comment replaced by a space."""
    return COMMENT_OR_LITERAL.sub(lambda match: ' ' if match.group(0).startswith('/') else match.group(0), text.replace('\r\n', '\n').replace('\\\n', ''))


TOKEN = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|[A-Za-z_]\w*|//[^\n]*|/\*.*?\*/|\s+|.', re.S)
ASM_WORDS = {'asm', '__asm__', '__asm'}


def unclosed_quote(text):
    """True when a quote opens nothing that closes on its line: GCC 2.95 accepts literals over several lines, whose spacing is data."""
    return any(token in ('"', "'") for token in TOKEN.findall(text))


def positional_lines(lines, positional):
    """The indexes of the lines of each statement that uses a position macro: a call split over lines takes its line from any of them.
    A statement ends at a `;`, `{` or `}` outside parentheses; a preprocessor line outside one stands alone."""
    marked, statement, used, depth = set(), [], False, 0
    for index, tokens in enumerate(lines):
        if depth == 0 and tokens[0].startswith('#'):
            if used:
                marked.update(statement)
            if positional.intersection(tokens):
                marked.add(index)
            statement, used = [], False
            continue
        statement.append(index)
        for token in tokens:
            used |= token in positional
            depth = max(0, depth + (token == '(') - (token == ')'))
            if depth == 0 and token in (';', '{', '}') and used:
                marked.update(statement)
                used = False
        if depth == 0 and tokens[-1] in (';', '{', '}'):
            statement = []
    if used:
        marked.update(statement)
    return marked


def logical_lines(text, positional):
    """[(line number, [tokens with their spacing collapsed], positional)] of a source: splices joined, comments as one space."""
    # line numbers are of physical lines; a spliced line keeps the number it starts on and the lines it swallowed are counted after it
    pieces, number, swallowed, buffer = [], 1, 0, []
    for raw in text.split('\n'):
        raw = raw.rstrip('\r')
        if raw.endswith('\\'):
            buffer.append(raw[:-1])
            swallowed += 1
            continue
        buffer.append(raw)
        pieces.append(''.join(buffer))
        pieces.extend([''] * swallowed)
        buffer, swallowed = [], 0
    pieces.append(''.join(buffer))
    joined = '\n'.join(pieces)
    if unclosed_quote(joined):  # a literal over several lines (or a stray quote): no spacing may be dropped, compare the text itself
        return [(0, [text])]
    lines, current, started, spaced = [], [], 1, False
    for match in TOKEN.finditer(joined):
        token = match.group(0)
        if token[0] in ' \t\f\v\r' or token.startswith(('//', '/*')) or token.isspace():
            newlines = token.count('\n')
            if token.startswith('/*'):  # a comment's newlines end no logical line
                number += newlines
                spaced = True
            elif newlines:
                if current:
                    lines.append((started, current))
                current, spaced = [], False
                number += newlines
            else:
                spaced = True
            continue
        if not current:
            started = number
        current.append((' ' if spaced and current else '') + token)
        spaced = False
    if current:
        lines.append((started, current))
    bare = [[token.lstrip() for token in tokens] for _, tokens in lines]
    marked = extended_asm_lines(bare) | positional_lines(bare, positional)
    return [(number if index in marked else 0, tokens) for index, (number, tokens) in enumerate(lines)]


def extended_asm_lines(lines):
    """The indexes of the lines of each asm statement that has operands (a `:`): GCC 2.95 keeps the file and line of those (ASM_OPERANDS)
    and hashes them. An asm label or a basic asm carries none."""
    marked, start, operands = set(), None, False
    for index, tokens in enumerate(lines):
        for token in tokens:
            if token in ASM_WORDS:
                start, operands = index, False
            elif start is not None and token == ':':
                operands = True
            elif start is not None and token == ';':
                if operands:
                    marked.update(range(start, index + 1))
                start = None
    if start is not None and operands:
        marked.update(range(start, len(lines)))
    return marked


def position_macros(base, current, changed):
    """Names of macros whose expansion depends on the line it is used on (__LINE__) or holds inline assembly."""
    bodies, operand_bodies = {}, {}
    for tree in (base, current):
        for path in [*all_headers(tree), *changed]:
            text = without_comments(tree.text(path))
            for match in re.finditer(r'^[ \t]*#[ \t]*define[ \t]+(\w+)(.*)$', text, re.M):
                bodies.setdefault(match.group(1), set()).update(re.findall(r'\w+', match.group(2)))
                operand_bodies[match.group(1)] = operand_bodies.get(match.group(1), '') + match.group(2)
    # macros that expand to __LINE__ or to an asm statement with operands, directly or through another macro
    found = {'__LINE__', 'assert'} | {name for name, body in operand_bodies.items() if ASM_WORDS & set(re.findall(r'\w+', body)) and ':' in re.sub(r'"(?:\\.|[^"\\])*"', '', body)}
    while True:
        more = {name for name, words in bodies.items() if name not in found and words & found}
        if not more:
            return found
        found |= more


def all_headers(tree):
    for directory, _, names in os.walk(os.path.join(tree.root, 'include')):
        for name in names:
            yield os.path.relpath(os.path.join(directory, name), tree.root)


def lexically_same(base, current, path, positional):
    old, new = base.read(path), current.read(path)
    if old is None or new is None:
        return False
    return old == new or logical_lines(old.decode('utf-8', 'replace'), positional) == logical_lines(new.decode('utf-8', 'replace'), positional)


def normalised_preprocessed(text):
    """The preprocessor's output without line markers and spacing; the file and line stay on lines of inline assembly."""
    if unclosed_quote(text):  # a literal over several lines: the text, line markers and all, is what has to be equal
        return text
    out, places, tokenised, written = [], [], [], []
    file, number = '', 0
    for line in text.split('\n'):
        if line.startswith('#'):
            marker = re.match(r'# (\d+) "((?:\\.|[^"\\])*)"', line)
            if marker:
                number, file = int(marker.group(1)), marker.group(2)
                continue
        tokens, spaced = [], []
        gap = False
        for token in TOKEN.findall(line):
            if token.isspace() or token.startswith(('//', '/*')):
                gap = True
                continue
            tokens.append(token)
            spaced.append((' ' if gap and spaced else '') + token)
            gap = False
        if tokens:
            tokenised.append(tokens)
            written.append(''.join(spaced))
            places.append(f'@{file}:{number}')
        number += 1
    marked = extended_asm_lines(tokenised)
    for index, tokens in enumerate(tokenised):
        if index in marked:
            out.append(places[index])
        out.append(written[index])
    return '\n'.join(out)
