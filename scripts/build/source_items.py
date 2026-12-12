# SPDX-License-Identifier: GPL-3.0-or-later
"""source_items.py: the C/C++ text of a source as top-level items, for make_whole_files.py.

split_items() cuts a source into its top-level items (includes, types, declarations, definitions, INCLUDE_ASM lines) and classify() names
what each is; code_only() blanks comments and literals so a scan sees only code; rename(), flatten_extern_c() and clean_text() rewrite
items; Merge collects the items of several per-function sources into one whole file (a type or helper two sources define differently keeps
its name in the first and takes the function's address as a suffix in the later ones); item_spans(), remove_item_at(), whole_file_of() and
insert_function() find, cut and insert items in a whole file. Text in, text out: no file, path or compiler is read here."""
import re

MANGLED = re.compile(r'^(?:__[a-z]{2,3}__\w+|__\d+[A-Za-z_]\w*|\w+?__(?:F|C?\d+[A-Za-z_])\w*)$')  # a g++ 2.95 mangled function name


def skip_literal(text, index):
    """The index after the comment, string or character literal that starts at `index`, or `index` when none starts there."""
    if text.startswith('//', index):
        end = text.find('\n', index)
        return len(text) if end < 0 else end
    if text.startswith('/*', index):
        end = text.find('*/', index + 2)
        return len(text) if end < 0 else end + 2
    if text[index] in '"\'':
        quote, position = text[index], index + 1
        while position < len(text) and text[position] != quote:
            position += 2 if text[position] == '\\' else 1
        return position + 1
    return index


def code_only(text):
    """`text` with comments removed and string contents kept (for classifying an item)."""
    pieces, index = [], 0
    while index < len(text):
        after = skip_literal(text, index)
        if after != index:
            if text[index] in '"\'':
                pieces.append(text[index:after])
            else:
                pieces.append(' ')
            index = after
        else:
            pieces.append(text[index])
            index += 1
    return ''.join(pieces)


def split_items(text):
    """The top-level items of a source, in order, each as its exact text (leading comments and whitespace included): a preprocessor line, a
    function definition (ends at its closing brace), an `extern "C" { }` block, or anything else ending with a semicolon at depth 0."""
    items, start, index, depth, mode = [], 0, 0, 0, None

    def finish(end):
        # a comment on the same line after the item belongs to it
        position = end
        while position < len(text) and text[position] in ' \t':
            position += 1
        if text.startswith('/*', position) or text.startswith('//', position):
            after = skip_literal(text, position)
            if '\n' not in text[position:after] or text.startswith('//', position):
                position = after
            else:
                position = end
        else:
            position = end
        items.append(text[start:position])
        return position

    while index < len(text):
        character = text[index]
        if depth == 0 and character == '#' and not code_only(text[start:index]).strip():
            line_start = text.rfind('\n', 0, index) + 1
            if not text[line_start:index].strip():
                end = index
                while True:
                    end = text.find('\n', end)
                    if end < 0:
                        end = len(text)
                        break
                    if text[end - 1] != '\\':
                        break
                    end += 1
                index = start = finish(end)
                continue
        after = skip_literal(text, index)
        if after != index:
            index = after
            continue
        if character == '{':
            if depth == 0:
                head = code_only(text[start:index]).strip()
                if re.search(r'\)\s*(?:const\s*)?$', head) or re.search(r'\)\s*:\s*\w', head):
                    mode = 'function'
                elif re.fullmatch(r'extern\s*"C(?:\+\+)?"', head) or head.startswith('namespace'):
                    mode = 'block'
                else:
                    mode = 'statement'
            depth += 1
        elif character == '}':
            depth -= 1
            if depth == 0 and mode in ('function', 'block'):
                index = start = finish(index + 1)
                mode = None
                continue
        elif character == ';' and depth == 0:
            index = start = finish(index + 1)
            mode = None
            continue
        index += 1
    if text[start:].strip():
        items.append(text[start:])
    return items


def classify(item):
    """(kind, name) of an item: kind is preprocessor, function, type, block or declaration; name is what it defines or declares (or None)."""
    code = code_only(item).strip()
    if code.startswith('#'):
        return 'preprocessor', code
    if not code:
        return 'comment', None
    if re.match(r'extern\s*"C(?:\+\+)?"\s*\{', code) or code.startswith('namespace'):
        return 'block', None
    head = code.split('{', 1)[0]
    if re.match(r'(?:typedef\b|(?:struct|union|enum|class)\s+\w+\s*(?:[:{]|$))', code) and not re.search(r'\)\s*(?:const\s*)?$', head.strip()):
        if code.startswith('typedef'):
            body = re.sub(r'\{.*\}', ' ', code, flags=re.S)
            pointer = re.search(r'\(\s*\*\s*(\w+)\s*\)', body)
            names = re.findall(r'(\w+)\s*(?:\[[^\]]*\]\s*)*;\s*$', body)
            return 'type', (pointer.group(1) if pointer else names[0] if names else None)
        return 'type', re.match(r'(?:struct|union|enum|class)\s+(\w+)', code).group(1)
    if code.rstrip().endswith('}') and '(' in head:
        return 'function', function_name(head)
    if '(' in code.split('=', 1)[0] and not re.match(r'[^(]*\(\s*\*', code):
        return 'declaration', function_name(code)
    names = re.findall(r'(\w+)\s*(?:\[[^\]]*\]\s*)*(?:=|;|,)', code.split('=', 1)[0] + ('=' if '=' in code else ''))
    return 'declaration', (names[0] if names else None)


def function_name(head):
    """The (possibly qualified) name in front of the first parenthesis of a function head."""
    match = re.search(r'((?:\w+\s*::\s*)*~?\w+)\s*\(', head)
    return re.sub(r'\s+', '', match.group(1)) if match else None


def normalized(item):
    """An item's code with comments and whitespace runs collapsed, for comparing two sources' items."""
    return re.sub(r'\s+', ' ', code_only(item)).strip()


def rename(text, name, new_name):
    """`text` with every identifier token `name` (outside comments and strings) replaced by `new_name`."""
    pieces, index = [], 0
    pattern = re.compile(r'(?<![\w$])%s(?![\w$])' % re.escape(name))
    while index < len(text):
        after = skip_literal(text, index)
        if after != index:
            pieces.append(text[index:after])
            index = after
            continue
        next_literal = min([position for position in (text.find('//', index), text.find('/*', index), text.find('"', index), text.find("'", index)) if position >= 0] or [len(text)])
        pieces.append(pattern.sub(new_name, text[index:next_literal]))
        index = next_literal
    return ''.join(pieces)


def leading_comments_length(item):
    """Length of the whitespace and comments in front of an item's first code character."""
    index = 0
    while index < len(item):
        if item[index].isspace():
            index += 1
        elif item.startswith('//', index):
            newline = item.find('\n', index)
            index = len(item) if newline < 0 else newline + 1
        elif item.startswith('/*', index):
            close = item.find('*/', index + 2)
            index = len(item) if close < 0 else close + 2
        else:
            break
    return index


def flatten_extern_c(text):
    """`text` with each top-level `extern "C" { }` block opened into items of its own, so that the merge compares (and renames) the
    declarations inside it one by one: a function declaration or definition and an `extern` variable declaration take the `extern "C"`
    prefix (the same linkage), written after the item's leading comments; a variable definition keeps a block of its own (with the prefix
    alone it would become a declaration); a `static` item, a type, a comment or a preprocessor line goes out as it is (linkage does not
    apply to it, and `extern "C" static` is not valid)."""
    pieces = []
    for item in split_items(text):
        code = code_only(item).strip()
        if not re.match(r'extern\s*"C"\s*\{', code):
            pieces.append(item)
            continue
        inner = item[item.index('{', item.index('extern')) + 1:item.rindex('}')]
        for part in split_items(inner):
            kind, _ = classify(part)
            part_code = code_only(part).strip()
            if kind in ('function', 'declaration') and part_code and not re.match(r'static\b', part_code):
                is_function = kind == 'function' or '(' in part_code.split('=', 1)[0]
                if part_code.startswith('extern') or is_function:
                    lead_length = leading_comments_length(part)
                    lead, body = part[:lead_length], part[lead_length:]
                    body = body if body.startswith('extern "C"') else 'extern "C" ' + re.sub(r'^extern\s+(?!")', '', body)
                    pieces.append(lead + body)
                else:
                    pieces.append('\nextern "C" {\n' + part.strip('\n') + '\n}\n')
            else:
                pieces.append(part)
    return ''.join(piece if piece.endswith('\n') else piece + '\n' for piece in pieces)


def clean_text(text):
    """The mechanical cleanups a whole file takes from its per-function sources: M2C_UNK as the s32 it is, tabs as four spaces, no trailing
    whitespace, no SPDX line (the whole file has one), and every `extern "C" { }` block opened into its items (flatten_extern_c)."""
    text = re.sub(r'\bM2C_UNK(?:32)?\b', 's32', text)
    lines = [line.replace('\t', '    ').rstrip() for line in text.split('\n')]
    lines = [line for line in lines if 'SPDX-License-Identifier' not in line]
    return flatten_extern_c('\n'.join(lines).strip('\n') + '\n')


def is_struct_definition(item):
    """True for a struct, union, class or enum with a body, or a typedef of one: the items whose clash takes a rename, not a drop."""
    code = code_only(item).strip()
    return '{' in code and bool(re.match(r'(?:typedef\s+)?(?:struct|union|class|enum)\b', code))


def to_c(text):
    """A C++ source's linkage spelled as C: `extern "C" T f();` becomes `extern T f();`, an `extern "C" { }` block its contents."""
    text = re.sub(r'extern\s*"C"\s*\{', '/* extern "C" { */', text)
    return re.sub(r'extern\s*"C"\s*', 'extern ', text)


def declared_name(item):
    """The name a declaration item declares, with its linkage and storage words ignored."""
    return classify(item)[1]


class Merge:
    """What a whole file holds while per-function sources are merged into it: its includes, the items already written (a later identical
    item is dropped), the struct-like and function definitions by name (a later different one is renamed) and, with `rename_declarations`,
    the first declaration of each name."""

    def __init__(self, language, wrap_c=True, rename_declarations=False):
        self.language, self.wrap_c, self.rename_declarations = language, wrap_c, rename_declarations
        self.includes, self.notes = [], []
        self.seen_text = set()
        self.defined = {}  # name -> normalized text of its first struct-like or function definition
        self.declared = {}  # name -> (normalized text, address of the source) of its first declaration or function definition

    def declare_definitions(self, text, address, source_is_c=False):
        """Records the function definitions of `text` as the first declarations of their names (rename_declarations), with their linkage:
        a C++ declaration of a function another source defines with C linkage (or the reverse) names another function."""
        source_linkage = 'C' if self.language == 'c' or (source_is_c and self.wrap_c) else 'C++'
        for item in split_items(text):
            kind, name = classify(item)
            if kind == 'function' and name:
                head = normalized(item.split('{', 1)[0])
                linkage = 'C' if re.match(r'extern\s*"C"', head) else source_linkage
                self.declared.setdefault(name, (linkage + ' ' + re.sub(r'^extern\s*(?:"C"\s*)?', '', head), address))

    def absorb(self, address, text, source_is_c):
        """The chunk a per-function source adds at its function's place: its includes are collected, an item written before is dropped, a
        struct or helper defined differently before takes the function's address as a suffix, a C source in C++ goes inside extern "C"."""
        text = clean_text(text)
        if self.language == 'c':
            text = to_c(text)
        for _ in range(50):
            clash = None
            for item in split_items(text):
                kind, name = classify(item)
                if name and '::' not in name and name in self.defined and self.defined[name] != normalized(item) and \
                        ((kind == 'type' and is_struct_definition(item)) or kind == 'function'):
                    clash = name
                    break
            if clash is None:
                break
            new_name = f'{clash}_{address:X}'
            self.notes.append(f'{clash} -> {new_name}')
            text = rename(text, clash, new_name)
        if self.rename_declarations:
            source_linkage = 'C' if self.language == 'c' or (source_is_c and self.wrap_c) else 'C++'
            for item in split_items(text):
                kind, name = classify(item)
                if kind != 'declaration' or not name or '::' in name:
                    continue
                code = normalized(item)
                linkage = 'C' if re.match(r'extern\s*"C"', code) else source_linkage
                key = linkage + ' ' + re.sub(r'^extern\s*(?:"C"\s*)?', '', code).rstrip(';').strip()
                if linkage == 'C' and self.language == 'c++' and MANGLED.match(name):
                    # a C declaration spelled with a C++ mangled name is the same symbol as the C++ declaration it mangles (g++ 2.95 also
                    # reads a name opening with `__` as an operator): it takes a name of its own, the link finds the callee by call site
                    new_name = f'c{address:X}{name}' if name.startswith('__') else f'{name}_{address:X}'
                    self.notes.append(f'declaration {name} -> {new_name}')
                    text = rename(text, name, new_name)
                    continue
                first = self.declared.setdefault(name, (key, address))
                if first[1] != address and first[0] != key:
                    self.notes.append(f'declaration {name} -> {name}_{address:X}')
                    text = rename(text, name, f'{name}_{address:X}')
        kept = []
        for item in split_items(text):
            kind, name = classify(item)
            key = normalized(item)
            if kind == 'preprocessor' and key.startswith('#include'):
                if key not in self.includes:
                    self.includes.append(key)
                continue
            if kind == 'comment' or (key and key in self.seen_text):
                continue
            self.seen_text.add(key)
            if name and ((kind == 'type' and is_struct_definition(item)) or kind == 'function'):
                self.defined.setdefault(name, key)
            kept.append(item.strip('\n') + '\n')
        chunk = '\n'.join(kept)
        if self.language == 'c++' and self.wrap_c and source_is_c and chunk.strip():
            chunk = 'extern "C" {\n' + chunk + '}\n'
        return chunk


def item_spans(text):
    """[(first line, last line, item text)] of the top-level items of `text` (1-based line numbers, an extern "C" block's items one by one)."""
    spans, offset = [], 0
    for item in split_items(text):
        first = text.count('\n', 0, offset) + 1
        code = code_only(item)
        inner = re.match(r'(\s*extern\s*"C"\s*\{)(.*)\}\s*$', code, flags=re.S)
        if inner and code.strip().startswith('extern'):
            block_start = offset + item.index('{') + 1
            inner_text = item[item.index('{') + 1:item.rindex('}')]
            inner_offset = block_start
            for inner_item in split_items(inner_text):
                inner_first = text.count('\n', 0, inner_offset) + 1
                spans.append((inner_first, inner_first + inner_item.rstrip('\n').count('\n'), inner_offset, inner_item))
                inner_offset += len(inner_item)
        else:
            spans.append((first, first + item.rstrip('\n').count('\n'), offset, item))
        offset += len(item)
    return spans


def remove_item_at(text, line):
    """(text without the top-level declaration or type that covers `line`, removed item) or (text, None) when a function body covers it."""
    for first, last, offset, item in item_spans(text):
        if first <= line <= last:
            kind, _ = classify(item)
            if kind in ('declaration', 'type'):
                return text[:offset] + '\n' * item.count('\n') + text[offset + len(item):], item
            return text, None
    return text, None


def tidy(text):
    """No run of more than one blank line (removed items leave their lines empty while the resolver works)."""
    return re.sub(r'\n{3,}', '\n\n', text).rstrip('\n') + '\n'


def include_asm_marker(address):
    """The pattern of the INCLUDE_ASM line of `address` in a whole file (any spelling of the hexadecimal, a comment after it)."""
    return re.compile(r'^[ \t]*INCLUDE_ASM\(\s*0x0*%X\s*\)\s*;[^\n]*\n?' % address, re.M | re.I)


def whole_file_of(address, wholes=None):
    """(start, end, file) of the whole file (config/us/whole_files.tsv) whose range holds `address`, or None."""
    if wholes is None:
        from asm_units import whole_files
        wholes = whole_files()
    return next(((start, end, file) for start, end, file in wholes if start <= address < end), None)


def insert_function(whole_text, address, source_text, source_is_c, language, wrap_c=True, rename_declarations=False):
    """(text, notes): the whole file with the INCLUDE_ASM line of `address` replaced by the per-function source, merged the way
    build_whole_file merges one (Merge): an item the file writes before that line is dropped from the source, a struct-like or function
    definition the file has anywhere and the source defines differently takes the address suffix in the source, a new include goes after
    the file's includes, and `#include "include_asm.h"` goes when no INCLUDE_ASM is left. Raises ValueError without that line."""
    marker = include_asm_marker(address).search(whole_text)
    if marker is None:
        raise ValueError(f'no INCLUDE_ASM({address:#X}) line in the whole file')
    merge = Merge(language, wrap_c, rename_declarations)
    for _, _, offset, item in item_spans(whole_text):
        kind, name = classify(item)
        key = normalized(item)
        if kind == 'preprocessor':
            if key.startswith('#include') and key not in merge.includes:
                merge.includes.append(key)
            continue
        if kind == 'comment':
            continue
        if offset < marker.start():
            merge.seen_text.add(key)
        if name and ((kind == 'type' and is_struct_definition(item)) or kind == 'function'):
            merge.defined.setdefault(name, key)
        if name and kind == 'function' and rename_declarations:
            merge.declared.setdefault(name, (normalized(item.split('{', 1)[0]), None))
    known = list(merge.includes)
    chunk = merge.absorb(address, source_text, source_is_c)
    text = whole_text[:marker.start()] + chunk + whole_text[marker.end():]
    added = [include for include in merge.includes if include not in known]
    if added:
        # after the file's last unconditional include: one inside `#if ... #endif` (a host-only block) would hide the new one from the build
        last, depth = None, 0
        for line in re.finditer(r'^[ \t]*#[ \t]*(if|ifdef|ifndef|endif|include)\b[^\n]*\n', text, re.M):
            directive = line.group(1)
            if directive.startswith('if'):
                depth += 1
            elif directive == 'endif':
                depth = max(depth - 1, 0)
            elif depth == 0:
                last = line
        at = last.end() if last else re.match(r'(?:(?://[^\n]*|/\*.*?\*/)?\n)*', text, re.S).end()
        text = text[:at] + ''.join(include + '\n' for include in added) + text[at:]
    if not re.search(r'^[ \t]*INCLUDE_ASM\(', text, re.M):
        text = re.sub(r'^#include "include_asm\.h"[^\n]*\n', '', text, flags=re.M)
    return text, merge.notes
