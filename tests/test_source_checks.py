#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Regression tests of the source checks: commit messages, cleanup, check_source, check_calls and the landing review. Run them all with `make test`, all but the repository scans with `make test-fast`."""
import os
import re
import unittest

import support  # puts scripts/ on sys.path
import check_calls  # noqa: E402
import check_cleanup  # noqa: E402
import check_source  # noqa: E402
import commit_msg  # noqa: E402
import make_whole_files  # noqa: E402


SAMPLE_DIFF = '\n'.join([
    'diff --git a/src/mat/Foo.c b/src/mat/Foo.c',
    '--- a/src/mat/Foo.c',
    '+++ b/src/mat/Foo.c',
    '@@ -3,0 +4,3 @@ int Foo(void)',
    '+    int value = M2C_FIELD(arg0, s32 *, 0x10);',
    '+    return value;',
    '+\tint tabbed; ',
    ''])


class DeadBlockTests(unittest.TestCase):
    def test_flags_a_block_behind_a_local_that_stays_zero(self):
        source = 'void F()\n{\n    int fProbe = 0;\n    if (fProbe) {\n        G();\n    }\n}\n'
        self.assertEqual(check_source.dead_blocks(source), [(4, 'if (fProbe) {')])

    def test_accepts_a_flag_that_is_assigned_later(self):
        source = 'void F()\n{\n    int found = 0;\n    found = G();\n    if (found) {\n    }\n}\n'
        self.assertEqual(check_source.dead_blocks(source), [])

    def test_accepts_a_flag_whose_address_is_taken(self):
        source = 'void F()\n{\n    int found = 0;\n    G(&found);\n    if (found) {\n    }\n}\n'
        self.assertEqual(check_source.dead_blocks(source), [])


class CommitMessageTests(unittest.TestCase):
    def test_accepts_type_and_summary(self):
        self.assertEqual(commit_msg.check('docs: explain the build\n\nbody'), [])

    def test_accepts_scope(self):
        self.assertEqual(commit_msg.check('feat(us): 1CBB58 exact match'), [])

    def test_rejects_unknown_type(self):
        self.assertTrue(commit_msg.check('decomp: add a thing'))

    def test_rejects_uppercase_scope(self):
        self.assertTrue(commit_msg.check('fix(Tools): a thing'))

    def test_rejects_long_body_line(self):
        self.assertTrue(commit_msg.check('docs: a thing\n\n' + 'word ' * 20))

    def test_accepts_long_url_line(self):
        self.assertEqual(commit_msg.check('docs: a thing\n\nhttps://example.com/' + 'x' * 100), [])

    def test_rejects_attribution_trailer(self):
        self.assertTrue(commit_msg.check('docs: a thing\n\nCo-Authored-By: Someone <a@b.c>'))

    def test_rejects_missing_type(self):
        self.assertTrue(commit_msg.check('Recover some names'))

    def test_rejects_trailing_period(self):
        self.assertTrue(commit_msg.check('docs: explain the build.'))

    def test_rejects_long_subject(self):
        self.assertTrue(commit_msg.check('fix: ' + 'x' * 130))

    def test_ignores_merge_commits(self):
        self.assertEqual(commit_msg.check('Merge branch main into topic'), [])


class CleanupTests(unittest.TestCase):
    def test_parse_diff_gives_line_numbers(self):
        self.assertEqual([number for number, _ in check_cleanup.parse_diff(SAMPLE_DIFF)['src/mat/Foo.c']], [4, 5, 6])

    def test_flags_raw_offsets_tabs_and_trailing_whitespace(self):
        problems = check_cleanup.check_lines(check_cleanup.parse_diff(SAMPLE_DIFF))
        self.assertEqual(len(problems), 3)  # the offset macro, then the tab and the trailing space of the last line
        self.assertIn('src/mat/Foo.c:4:', problems[0])

    def test_clean_lines_pass(self):
        self.assertEqual(check_cleanup.check_lines({'src/mat/Foo.c': [(1, 'int Foo(void) { return 1; }')]}), [])

    def test_other_files_are_not_code(self):
        self.assertEqual(check_cleanup.check_lines({'docs/a.md': [(1, 'M2C_FIELD tab\t')]}), [])

    def test_local_fixed_width_typedef_in_source_fails(self):
        line = 'typedef signed char s8; typedef long long s64;'
        self.assertEqual(len(check_cleanup.check_lines({'src/mat/Foo.c': [(1, line)]})), 1)

    def test_local_quadword_typedef_in_source_fails(self):
        line = 'typedef int QW __attribute__((mode(TI)));'
        self.assertEqual(len(check_cleanup.check_lines({'src/mat/Foo.cpp': [(1, line)]})), 1)

    def test_fixed_width_typedef_in_shared_header_passes(self):
        self.assertEqual(check_cleanup.check_lines({'include/types.h': [(1, 'typedef long s64;')]}), [])

    def test_other_typedef_in_source_passes(self):
        self.assertEqual(check_cleanup.check_lines({'src/mat/Foo.c': [(1, 'typedef s32 Count;')]}), [])

    def test_game_data_files_are_flagged(self):
        flagged = check_cleanup.check_files(['work/elf/SCUS_973.16', 'a/b.irx', 'x/y.s', 'build/a', 'tools/wibo'])
        self.assertEqual(len(flagged), 5)

    def test_tree_counts_cast_offsets_per_module(self):
        counts = check_cleanup.tree_counts([('src/mat/Foo.cpp', 'x = *(int *)(self + 0x10);\ny = 1;')])
        self.assertEqual(counts['mat']['cast_offset'], 1)

    def test_tree_counts_char_offsets(self):
        counts = check_cleanup.tree_counts([('src/mat/Foo.cpp', 'p = (char *)pbtn + 0xB4;')])
        self.assertEqual(counts['mat']['char_offset'], 1)

    def test_tree_counts_skip_headers_outside_src(self):
        self.assertEqual(check_cleanup.tree_counts([('include/so.h', 'struct SO { char pad[4]; };')]), {})

    def test_tree_counts_give_zero_for_clean_module(self):
        self.assertEqual(check_cleanup.tree_counts([('src/mat/Foo.cpp', 'int Foo(void) { return 1; }')])['mat']['padding'], 0)

    def test_source_files_are_not_flagged(self):
        self.assertEqual(check_cleanup.check_files(['src/mat/Foo.c', 'tools/README.md', 'docs/build/building.md', 'scripts/workflow.py']), [])

    def warnings_for(self, line):
        return check_cleanup.warn_lines({'src/mat/Foo.cpp': [(1, line)]})

    def test_warns_on_local_so(self):
        self.assertEqual(len(self.warnings_for('struct SO { PHYS *pphys; };')), 1)

    def test_warns_on_local_dl(self):
        self.assertEqual(len(self.warnings_for('struct DL { char *first; char *last; int offset; };')), 1)

    def test_warns_on_local_lo(self):
        self.assertEqual(len(self.warnings_for('struct LO { int x; };')), 1)

    def test_warns_on_local_sw(self):
        self.assertEqual(len(self.warnings_for('struct SW { int scope; };')), 1)

    def test_warns_on_local_allocreq(self):
        self.assertEqual(len(self.warnings_for('struct ALLOCREQ { int cb; int cbAlign; };')), 1)

    def test_warns_on_local_jt(self):
        self.assertEqual(len(self.warnings_for('struct JT { int jts; };')), 1)

    def test_warns_on_local_bentley(self):
        self.assertEqual(len(self.warnings_for('struct BENTLEY { int state; };')), 1)

    def test_warns_on_local_goal(self):
        self.assertEqual(len(self.warnings_for('struct GOAL { int state; };')), 1)

    def test_shared_header_may_define_so(self):
        self.assertEqual(check_cleanup.warn_lines({'include/so.h': [(1, 'struct SO {')]}), [])

    def test_warns_on_padding_member(self):
        self.assertEqual(len(self.warnings_for('struct TARGET { char pad0[0x58]; XF *pxf; };')), 1)

    def test_warns_on_cast_offset(self):
        self.assertEqual(len(self.warnings_for('    *(float *)(base + 0x1434) = g_2dded0;')), 1)

    def test_warns_on_hand_written_vtable_call(self):
        self.assertEqual(len(self.warnings_for('    vt->fn((char *)pobject + vt->delta, 6, 0, 0, 0, 0);')), 1)

    def test_warns_on_bare_long_outside_typedef(self):
        self.assertEqual(len(self.warnings_for('    long value = 0;')), 1)

    def test_typedef_of_long_is_not_warned(self):
        self.assertEqual(self.warnings_for('typedef long s64;'), [])

    def test_typed_member_access_is_not_warned(self):
        self.assertEqual(self.warnings_for('    pso->pxfLinear = pxf;'), [])

    def test_warnings_do_not_count_as_problems(self):
        self.assertEqual(check_cleanup.check_lines({'src/mat/Foo.cpp': [(1, '    long value = 0;')]}), [])


class CheckSourceTests(unittest.TestCase):
    def kinds(self, text):
        return [(kind, message.split(':')[0]) for _, kind, message in check_source.problems(text)]

    def test_a_clean_source_has_no_problems(self):
        self.assertEqual(check_source.problems('struct A { int x; };\nint f(A *a)\n{\n    return a->x;\n}\n'), [])

    def test_inline_asm_is_banned(self):
        self.assertEqual(self.kinds('void f() { asm volatile("nop"); }\n')[0][0], 'banned')

    def test_the_shared_sqrt_helper_is_not_banned(self):
        self.assertEqual(check_source.problems('float Sqrt(float x)\n{\n    float r;\n    asm volatile("sqrt.s %0, %1" : "=f"(r) : "f"(x));\n    return r;\n}\n'), [])

    def test_a_scheduling_helper_needs_its_fence_ok_comment(self):
        bare = 'void f(int x)\n{\n    SchedulingBarrier();\n}\n'
        self.assertEqual([kind for kind, _ in self.kinds(bare)], ['cleanup'])
        said = 'void f(int x)\n{\n    SchedulingBarrier(); // fence-ok: keeps the call out of the delay slot\n}\n'
        self.assertEqual(check_source.problems(said), [])
        fence = 'void f(int x)\n{\n    REGISTER_FENCE(x); // fence-ok: x keeps its register\n}\n'
        self.assertEqual(check_source.problems(fence), [])

    def test_a_raw_empty_barrier_is_still_banned(self):
        self.assertEqual(self.kinds('void f() { __asm__ __volatile__(""); }\n')[0][0], 'banned')

    def test_raw_m2c_offsets_are_a_cleanup_problem(self):
        self.assertEqual(self.kinds('int f(char *p) { return M2C_FIELD(p, int *, 4); }\n'), [('cleanup', 'M2C_UNK / M2C_FIELD')])

    def test_tabs_and_trailing_whitespace_are_a_cleanup_problem(self):
        self.assertEqual(sorted(message for _, message in self.kinds('int x;\t\nint y; \n')), ['a tab', 'trailing whitespace', 'trailing whitespace'])

    def test_a_scratch_array_nothing_uses_is_a_padding_local(self):
        found = self.kinds('int f(int a)\n{\n    int scratch[4];\n    (void)scratch;\n    return a;\n}\n')
        self.assertEqual(found, [('cleanup', 'padding local')])

    def test_an_unused_array_is_a_padding_local_whatever_its_name(self):
        found = self.kinds('int f(int a)\n{\n    int reserved[2];\n    (void)reserved;\n    return a;\n}\n')
        self.assertEqual(found, [('cleanup', 'padding local')])

    def test_an_unused_scalar_is_a_padding_local_whatever_its_name(self):
        self.assertEqual(self.kinds('int f(int a)\n{\n    int dead;\n    return a;\n}\n'), [('cleanup', 'padding local')])

    def test_an_unused_local_of_a_named_struct_type_is_allowed(self):
        self.assertEqual(check_source.problems('struct VECTOR { float x, y, z, w; };\nint f(int a)\n{\n    VECTOR hitPosition;\n    return a;\n}\n'), [])

    def test_a_scalar_set_from_a_call_is_not_padding(self):
        self.assertEqual(check_source.problems('int g();\nint f()\n{\n    int ignored = g();\n    return 0;\n}\n'), [])

    def test_struct_members_after_a_define_with_parentheses_are_not_locals(self):
        text = '#define FIELD(expr, offset) ((expr) + (offset))\nstruct Slot {\n    int buffer;\n    int pad[3];\n};\nint f(Slot *slot)\n{\n    return slot->buffer;\n}\n'
        self.assertEqual(check_source.problems(text), [])

    def test_a_scratch_buffer_a_callee_fills_is_not_padding(self):
        self.assertEqual(check_source.problems('void g(int *);\nint f()\n{\n    int scratch[3];\n    g(scratch);\n    return scratch[0];\n}\n'), [])

    def test_a_struct_member_named_unused_is_not_a_local(self):
        self.assertEqual(check_source.problems('struct A {\n    int unused;\n    int x;\n};\n'), [])

    def test_a_banned_source_goes_to_the_asm_archive_and_the_rest_to_cleanup_pending(self):
        banned = check_source.problems('void f() { asm("nop"); }\n')
        unclean = check_source.problems('int f(char *p) { return M2C_FIELD(p, int *, 4); }\n')
        self.assertEqual((check_source.destination(banned), check_source.destination(unclean)), ('asm-archive', 'cleanup-pending'))


class ReviewTests(unittest.TestCase):
    LOCAL = 'int f(int *p)\n{\n    int newline = 10;\n    p[0] = newline;\n    if (p[1] == newline) return 1;\n    return 0;\n}\n'

    def test_a_local_that_only_holds_a_literal_for_two_uses_is_a_warning(self):
        self.assertEqual([message.split(':')[0] for _, _, message in check_source.review(self.LOCAL)], ['literal local'])

    def test_a_local_that_changes_is_not_a_literal_holder(self):
        text = 'int f(int *p)\n{\n    int count = 0;\n    while (p[count]) count++;\n    return count;\n}\n'
        self.assertEqual(check_source.review(text), [])

    def test_a_local_read_from_memory_is_not_a_literal_holder(self):
        text = 'int f(int *p)\n{\n    int first = p[0];\n    p[1] = first;\n    p[2] = first;\n    return 0;\n}\n'
        self.assertEqual(check_source.review(text), [])

    def test_a_constant_true_condition_is_a_warning(self):
        text = 'int f(int x)\n{\n    if (x == 0 || 1) return 1;\n    return 0;\n}\n'
        self.assertEqual([message.split(':')[0] for _, _, message in check_source.review(text)], ['constant condition'])

    def test_review_never_fails_problems(self):
        self.assertEqual(check_source.problems(self.LOCAL), [])


class DataDefinitionTests(unittest.TestCase):
    def kinds(self, text):
        return [message for _, _, message in check_source.data_definitions(text)]

    def test_a_marked_scalar_constant_is_allowed(self):
        self.assertEqual(self.kinds('// data-ok: pooled float\nconst float g_x = 1.5f;\n'), [])

    def test_a_definition_without_the_marker_is_banned(self):
        self.assertEqual(len(self.kinds('const float g_x = 1.5f;\n')), 1)

    def test_a_large_table_typed_from_its_reader_is_allowed(self):
        self.assertEqual(self.kinds('// data-ok: typed from PeopidFind\nconst int g_t[4000] = {0};\n'), [])

    def test_a_long_plain_word_array_without_its_reader_is_banned(self):
        self.assertIn('a dump in words', self.kinds('// data-ok: table\nconst unsigned int g_t[65] = {0};\n')[0])

    def test_a_zero_buffer_with_a_zero_initializer_is_allowed(self):
        self.assertEqual(self.kinds('// data-ok: zero buffer, ruled 2026-11-28\nunsigned int D_002C6858[1018] = {0};\n'), [])

    def test_a_zero_buffer_marker_on_a_non_zero_initializer_is_banned(self):
        self.assertIn('non-zero initializer', self.kinds('// data-ok: zero buffer\nunsigned int g_t[65] = {1};\n')[0])

    def test_a_zero_buffer_marker_does_not_allow_a_long_byte_array(self):
        self.assertIn('a dump, not typed data', self.kinds('// data-ok: zero buffer\nunsigned char g_b[4072] = {0};\n')[0])

    def test_a_long_string_is_not_a_dump(self):
        self.assertEqual(self.kinds('// data-ok: message\nconst char g_s[80] = "' + 'x' * 79 + '";\n'), [])

    def test_an_extern_definition_is_checked(self):
        self.assertEqual(len(self.kinds('extern const float g_x = 1.5f;\n')), 1)

    def test_a_long_byte_array_is_banned_as_a_dump(self):
        self.assertIn('a dump, not typed data', self.kinds('// data-ok: bytes\nconst unsigned char g_b[65] = {0};\n')[0])

    def test_an_extern_declaration_and_a_static_constant_are_not_definitions(self):
        self.assertEqual(self.kinds('extern float g_x;\nstatic const float huge = 1.0e30f;\n'), [])

    def test_a_local_with_an_initializer_is_not_a_definition(self):
        self.assertEqual(self.kinds('void f()\n{\n    float a = 1.0f;\n}\n'), [])


class LocalSharedTypeReviewTests(unittest.TestCase):
    """scripts/matching/check_source.py review: a local copy of a shared type, and padding members, are named (never failures)."""

    def test_a_local_copy_of_a_shared_type_is_named(self):
        found = check_source.review('struct CRef {\n    int tagk;\n};\n')
        self.assertIn('a local copy of the shared type CRef', ' '.join(message for _, _, message in found))

    def test_a_type_of_its_own_is_not_named(self):
        self.assertEqual([entry for entry in check_source.review('struct ONLY_HERE_9Z {\n    int x;\n};\n') if 'shared type' in entry[2]], [])

    def test_a_padding_member_is_named(self):
        found = check_source.review('struct ONLY_HERE_9Z {\n    int pad[2];\n};\n')
        self.assertIn('padding member', ' '.join(message for _, _, message in found))

    def test_a_pad_array_in_a_one_line_local_struct_is_named(self):
        text = 'void F()\n{\n    struct L { int h; int pad[3]; float g[4]; } l;\n    l.h = 0;\n}\n'
        self.assertEqual(check_source.frame_padding_locals(text), [(3, 'int pad[3]')])

    def test_a_junk_vector_in_a_local_struct_is_named(self):
        text = 'void F(int x)\n{\n    struct L { QW copy; QW junk; QW mat; } l;\n}\n'
        self.assertEqual([member for _, member in check_source.frame_padding_locals(text)], ['QW junk'])

    def test_an_unknown_gap_in_a_local_struct_is_named(self):
        text = 'void F()\n{\n    struct L { EMITGEN gen; u8 unknown_0x14[0xC]; EMITGEN target; } l;\n}\n'
        self.assertEqual([member for _, member in check_source.frame_padding_locals(text)], ['u8 unknown_0x14[0xC]'])

    def test_a_local_struct_of_real_locals_is_not_named(self):
        text = 'void F()\n{\n    struct L { int h; float g[4]; } l;\n}\n'
        self.assertEqual(check_source.frame_padding_locals(text), [])

    def test_a_file_level_struct_is_left_to_the_padding_member_check(self):
        self.assertEqual(check_source.frame_padding_locals('struct S { int a; int pad[3]; };\nvoid F() { }\n'), [])

    def test_a_struct_nested_in_a_file_level_type_is_not_a_local(self):
        self.assertEqual(check_source.frame_padding_locals('struct S {\n    void M() const;\n    struct { int pad; } inner;\n};\n'), [])

    def test_the_review_names_frame_filler_once(self):
        text = 'void F()\n{\n    struct L {\n        int h;\n        int pad[3];\n    } l;\n}\n'
        messages = [message for _, _, message in check_source.review(text) if 'pad' in message]
        self.assertEqual(len(messages), 2)  # the multi-line pad array (padding member, line 5) and the struct line (frame filler, line 3)

    def test_the_tsearch_zero_of_0x1d54b8_is_named_twice(self):
        text = 'struct CRef {\n    int tagk;\n    int n;\n    int pad[2];\n};\n'
        kinds = [message.split(':')[0].split(' (')[0] for _, _, message in check_source.review(text)]
        self.assertEqual(sum('CRef' in message for _, _, message in check_source.review(text)), 1)
        self.assertIn('padding member', ' '.join(kinds))


class VerifiedTableTests(unittest.TestCase):
    """check_source.py: a byte array over 64 elements passes with `data-ok: verified table: <rule>` (a table the original wrote as a literal and
    a test proves against its rule: __clz_tab, _ctype_); without it, or as a plain data-ok, it stays a dump."""
    BODY = 'extern const unsigned char D_00000000[256] = {%s};\n' % ', '.join(['0'] * 256)

    def test_the_marker_lets_a_byte_table_pass(self):
        found = check_source.data_definitions('// data-ok: verified table: tab[i] == bit_length(i)\n' + self.BODY)
        self.assertEqual(found, [])

    def test_a_plain_marker_stays_a_dump(self):
        found = check_source.data_definitions("// data-ok: retail's bytes\n" + self.BODY)
        self.assertEqual([entry[1] for entry in found], ['banned'])

    def test_a_marker_without_a_rule_is_not_enough(self):
        found = check_source.data_definitions('// data-ok: verified table:\n' + self.BODY)
        self.assertEqual([entry[1] for entry in found], ['banned'])

    def test_the_marker_does_not_lift_the_word_array_rule(self):
        body = 'extern const unsigned int D_00000000[256] = {%s};\n' % ', '.join(['0'] * 256)
        found = check_source.data_definitions('// data-ok: verified table: x\n' + body)
        self.assertEqual([entry[1] for entry in found], ['banned'])


class VerifiedByteTableTests(unittest.TestCase):
    """The byte tables the repository defines with `data-ok: verified table` are proved against their rules here: libgcc's __clz_tab (entry i is the
    bit length of i, four copies) and newlib's _ctype_ (entry 1 + c is the class flags of the character c, from include/ctypeflags.h)."""
    ROOT = os.path.dirname(support.SCRIPTS)

    def initializer(self, path):
        """The text between the braces of the one initializer of a source (comments removed)."""
        with open(os.path.join(self.ROOT, path), encoding='utf-8') as handle:
            text = re.sub(r'//[^\n]*', '', handle.read())
        return text[text.index('= {') + 3:text.rindex('}')]

    def flags(self):
        with open(os.path.join(self.ROOT, 'include', 'ctypeflags.h'), encoding='utf-8') as handle:
            return {name: int(value, 16) for name, value in re.findall(r'#define (CTYPE_\w+) (0x[0-9a-fA-F]+)', handle.read())}

    def test_every_clz_table_is_the_bit_length_of_its_index(self):
        for address in ('2aae18', '2aaf18', '2ab018', '2ab118'):
            values = [int(word) for word in self.initializer(f'src/rodata/sdk_{address}.cpp').replace('\n', ' ').split(',') if word.strip()]
            self.assertEqual(values, [index.bit_length() for index in range(256)], address)

    def test_the_ctype_table_is_the_class_flags_of_each_character(self):
        flags = self.flags()
        entries = []
        for word in self.initializer('src/rodata/sdk_2aa6a0.cpp').replace('\n', ' ').split(','):
            if word.strip():
                entries.append(sum(flags[name] if name in flags else int(name, 0) for name in re.split(r'\s*\|\s*', word.strip())))

        def classes(code):
            character = chr(code)
            value = 0
            value |= flags['CTYPE_UPPER'] if 'A' <= character <= 'Z' else 0
            value |= flags['CTYPE_LOWER'] if 'a' <= character <= 'z' else 0
            value |= flags['CTYPE_DIGIT'] if '0' <= character <= '9' else 0
            value |= flags['CTYPE_SPACE'] if character in '\t\n\v\f\r ' else 0
            value |= flags['CTYPE_PUNCT'] if 33 <= code <= 47 or 58 <= code <= 64 or 91 <= code <= 96 or 123 <= code <= 126 else 0
            value |= flags['CTYPE_CONTROL'] if code < 32 or code == 127 else 0
            value |= flags['CTYPE_HEX'] if character in 'abcdefABCDEF' else 0
            value |= flags['CTYPE_BLANK'] if character == ' ' else 0
            return value
        self.assertEqual(entries, [0] + [classes(code) for code in range(256)])


class CheckCallsTests(unittest.TestCase):
    MATCHED = [('struct SW;\nvoid RestartBootQueue(void) { }\nextern SW B_003DD490;\n', False),
               ('void RestartBootQueue(void);\n', False)]

    def flags(self, draft, c_file=False):
        arities, types = check_calls.learn(self.MATCHED)
        return check_calls.flags(draft, c_file, 'Draft', arities, types)

    def test_a_callee_with_an_extra_argument_is_flagged(self):
        self.assertEqual(self.flags('void RestartBootQueue(int next);\n'), ['RestartBootQueue: 1 args, matched code 0'])

    def test_unspecified_arguments_in_c_are_not_flagged(self):
        self.assertEqual(self.flags('void RestartBootQueue();\n', c_file=True), [])

    def test_a_struct_global_declared_as_bytes_is_flagged(self):
        self.assertEqual(self.flags('extern char B_003DD490[];\n'), ['global B_003DD490: declared char[], matched code SW'])

    def test_a_struct_return_counts_its_hidden_address(self):
        arities, types = check_calls.learn([('struct CRef { int a, b; };\nvoid RefEval(CRef *pref, int p, int f);\n', False)])
        draft = 'struct CRef { int a, b; };\nCRef RefEval(int p, int f);\n'
        self.assertEqual(check_calls.flags(draft, False, 'Draft', arities, types), [])

    def test_a_matching_declaration_is_not_flagged(self):
        self.assertEqual(self.flags('void RestartBootQueue(void);\nextern SW B_003DD490;\n'), [])


class LandingToolTests(unittest.TestCase):
    WHOLES = [(0x100000, 0x100100, 'm/file.cpp')]

    def test_a_function_in_its_whole_file_counts_as_landed(self):
        text = '#include "include_asm.h"\nINCLUDE_ASM(0X100080);\nextern "C" void LoadSndFromBrx(int a)\n{\n}\n'
        self.assertTrue(make_whole_files.already_landed(0x100000, 'LoadSndFromBrx', self.WHOLES, text))

    def test_a_function_still_from_assembly_is_not_landed(self):
        text = '#include "include_asm.h"\nINCLUDE_ASM(0X100000);\nvoid LoadSndFromBrx(int a);\n'
        self.assertFalse(make_whole_files.already_landed(0x100000, 'LoadSndFromBrx', self.WHOLES, text))

    def test_a_local_holding_a_global_address_is_reported(self):
        text = 'extern GSR D_002DEB80;\nvoid f()\n{\n    GSR *gs = &D_002DEB80;\n    gs->a = 1;\n}\n'
        self.assertEqual(check_source.global_address_locals(text), [(4, 'GSR *gs = &D_002DEB80;')])

    def test_a_pointer_to_a_local_is_not_reported(self):
        text = 'void f()\n{\n    VECTOR v;\n    VECTOR *pv = &v;\n    pv->x = 1;\n}\n'
        self.assertEqual(check_source.global_address_locals(text), [])

    def test_a_c_definition_does_not_outvote_the_callers(self):
        matched = [('float func_00153638(float g) { return g; }\n', True), ('float func_00153638(void *p, float g);\n', False),
                   ('float func_00153638(void *p, float g);\n', False)]
        arities, types = check_calls.learn(matched)
        self.assertEqual(check_calls.flags('float func_00153638(void *p, float g);\n', False, 'Draft', arities, types), [])


if __name__ == '__main__':
    unittest.main()
