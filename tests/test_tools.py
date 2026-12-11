#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Regression tests for the scripts that need neither the game nor the compiler: `python3 -m unittest discover -s tests -v`."""
import json
import os
import re
import shutil
import sys
import struct
import tempfile
import unittest

HERE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'scripts')
sys.path[:0] = [HERE, os.path.join(HERE, 'build'), os.path.join(HERE, 'matching'), os.path.join(HERE, 'vu')]
sys.path.insert(0, os.path.join(HERE, 'build'))

import asm_units  # noqa: E402
import function_registry  # noqa: E402
import tables  # noqa: E402
import blockers_report  # noqa: E402
import check_calls  # noqa: E402
import check_cleanup  # noqa: E402
import claim  # noqa: E402
import check_source  # noqa: E402
import adopt  # noqa: E402
import classify_blockers  # noqa: E402
import call_graph  # noqa: E402
import pointer_tables  # noqa: E402
import layers  # noqa: E402
import check_host_syntax  # noqa: E402
import classify_diffs  # noqa: E402
import check_unit  # noqa: E402
import commit_msg  # noqa: E402
import boundaries  # noqa: E402
import compile_unit  # noqa: E402
import delay_slots  # noqa: E402
import original_data  # noqa: E402
import zero_objects  # noqa: E402
import credit_audit  # noqa: E402
import harvest  # noqa: E402
import export_nonmatching  # noqa: E402
import list_functions  # noqa: E402
import make_whole_files  # noqa: E402
import export_src  # noqa: E402
import idioms  # noqa: E402
import meaning_rewrites  # noqa: E402
import mutate  # noqa: E402
import neighborhood  # noqa: E402
import permute  # noqa: E402
import permute_stores  # noqa: E402
import search_guard  # noqa: E402
import history  # noqa: E402
import status  # noqa: E402
import constructor_list  # noqa: E402
import view_headers  # noqa: E402
import aliased_globals  # noqa: E402
import suffixed_globals  # noqa: E402
import scalar_pointer_globals  # noqa: E402
import sitesearch  # noqa: E402
import source_tree  # noqa: E402
import tsearch  # noqa: E402
import boundary_suspects  # noqa: E402
import rules  # noqa: E402
import park  # noqa: E402
import record  # noqa: E402
import progress  # noqa: E402
import pair_versions  # noqa: E402
import version_check  # noqa: E402
import pal_report  # noqa: E402
import disc_extract  # noqa: E402
import prologue_profile  # noqa: E402
import vuasm  # noqa: E402
import vudis  # noqa: E402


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


SAMPLE_DIFF = '\n'.join([
    'diff --git a/src/mat/Foo.c b/src/mat/Foo.c',
    '--- a/src/mat/Foo.c',
    '+++ b/src/mat/Foo.c',
    '@@ -3,0 +4,3 @@ int Foo(void)',
    '+    int value = M2C_FIELD(arg0, s32 *, 0x10);',
    '+    return value;',
    '+\tint tabbed; ',
    ''])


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


class AssemblyUnitTests(unittest.TestCase):
    CHUNK = ['.align 3\n', 'glabel func_00100000\n', '    /* 80 00100000 00000000 */  nop\n',
             '    /* 84 00100004 00000000 */  nop\n', '    /* 88 00100008 00000000 */  nop\n',
             '.size func_00100000, . - func_00100000\n']

    def test_split_adds_a_label_and_moves_the_size_with_its_label(self):
        pieces = asm_units.split_chunk(self.CHUNK, {0x100008})
        self.assertEqual(len(pieces), 2)
        self.assertIn('glabel func_00100008\n', pieces[1])
        self.assertFalse(any(line.startswith('.size') for line in pieces[1]))

    def test_no_split_at_the_start_of_a_chunk(self):
        self.assertEqual(len(asm_units.split_chunk(self.CHUNK, {0x100000})), 1)

    def test_split_keeps_an_existing_label(self):
        lines = self.CHUNK[:3] + ['  glabel inner\n'] + self.CHUNK[3:]
        pieces = asm_units.split_chunk(lines, {0x100004})
        self.assertEqual([line for line in pieces[1] if 'glabel' in line], ['  glabel inner\n'])


class WholeFileTests(unittest.TestCase):
    def test_whole_files_are_read_as_ranges(self):
        import tempfile
        with tempfile.NamedTemporaryFile('w', suffix='.tsv', delete=False) as handle:
            handle.write('start\tend\tfile\n0x116CA0\t0x117030\tmemory-bez/ary.cpp\n')
        self.addCleanup(os.remove, handle.name)
        self.assertEqual(asm_units.whole_files(handle.name), [(0x116CA0, 0x117030, 'memory-bez/ary.cpp')])

    def test_missing_list_means_no_whole_files(self):
        self.assertEqual(asm_units.whole_files('/nonexistent/whole_files.tsv'), [])

    def test_whole_file_bounds_are_split_points(self):
        self.assertTrue(all({start, end} <= asm_units.split_points() for start, end, _ in asm_units.whole_files()))


class MergeTests(unittest.TestCase):
    def test_chunk_inside_a_matched_function_is_folded_in(self):
        functions = [{'address': 0x100000, 'lines': ['a\n']}, {'address': 0x100050, 'lines': ['b\n']}, {'address': 0x100058, 'lines': ['c\n']}]
        merged = asm_units.merge_spans(functions, {0x100000: 0x58})
        self.assertEqual([(f['address'], f['lines']) for f in merged], [(0x100000, ['a\n', 'b\n']), (0x100058, ['c\n'])])

    def test_chunk_after_the_span_is_kept(self):
        functions = [{'address': 0x100000, 'lines': ['a\n']}, {'address': 0x100058, 'lines': ['c\n']}]
        self.assertEqual(len(asm_units.merge_spans(functions, {0x100000: 0x58})), 2)


class CategoryConfigTests(unittest.TestCase):
    ROOT = os.path.join(HERE, '..')

    def setUp(self):
        import csv
        import json
        with open(os.path.join(self.ROOT, 'config', 'us', 'categories.json')) as categories_file:
            self.config = json.load(categories_file)
        with open(os.path.join(self.ROOT, 'config', 'recovered', 'modules.tsv')) as modules_file:
            self.modules = {row['module'] for row in csv.DictReader(modules_file, delimiter='\t')}

    def test_every_sly1_file_has_a_subsystem(self):
        tokens = {token for module in self.modules if module != 'sdk' and not module.startswith('new_') for token in module.split('+')}
        missing = sorted(token for token in tokens - {'sdk'} if token not in self.config['files'])
        self.assertEqual(missing, [])

    def test_subsystems_are_defined_categories(self):
        ids = {category['id'] for category in self.config['categories']}
        used = set(self.config['files'].values()) | set(self.config.get('modules', {}).values())
        self.assertEqual(sorted(used - ids), [])

    def test_overrides_name_real_modules(self):
        self.assertEqual(sorted(set(self.config.get('modules', {})) - self.modules), [])


class NonMatchingTests(unittest.TestCase):
    def test_lowest_score_wins(self):
        self.assertEqual(export_nonmatching.choose([(9, 'a.c', 'c'), (3, 'b.cpp', 'c++')]), (3, 'b.cpp', 'c++'))

    def test_first_candidate_wins_a_tie(self):
        self.assertEqual(export_nonmatching.choose([(3, 'hand.cpp', 'c++'), (3, 'draft.c', 'c')])[1], 'hand.cpp')

    def test_sources_that_do_not_compile_are_skipped(self):
        self.assertEqual(export_nonmatching.choose([(None, 'a.c', 'c'), (12, 'b.c', 'c')])[1], 'b.c')
        self.assertIsNone(export_nonmatching.choose([(None, 'a.c', 'c')]))

    def test_names_become_file_names(self):
        self.assertEqual(export_nonmatching.file_name('func_001B2940'), 'fun_001b2940')
        self.assertEqual(export_nonmatching.file_name('Foo::Bar'), 'Foo__Bar')


class RegisterAllocationReportTests(unittest.TestCase):
    def test_a_register_swap_is_classified_as_registers(self):
        import regalloc
        ours = [('00000001', 'addu a0,a1,a2'), ('00000002', 'jr ra')]
        retail = [('00000003', 'addu v1,a1,a2'), ('00000002', 'jr ra')]
        self.assertEqual(regalloc.classify(ours, retail), ('registers', 2, 2))

    def test_the_same_words_are_exact(self):
        import regalloc
        rows = [('00000001', 'nop')]
        self.assertEqual(regalloc.classify(rows, rows)[0], 'EXACT')

    def test_other_instructions_are_code(self):
        import regalloc
        self.assertEqual(regalloc.classify([('1', 'nop')], [('2', 'jr ra')])[0], 'code')


    def test_the_replay_tools_load_and_find_dumps_by_suffix(self):
        import globalalloc
        import regalloc
        import sched1
        self.assertTrue(callable(globalalloc.model_from_text) and callable(sched1.replay_function))
        with tempfile.TemporaryDirectory() as directory:
            with self.assertRaises(RuntimeError):
                regalloc.dump(directory, 'lreg')
            open(os.path.join(directory, 'unit.cc.lreg'), 'w').close()
            self.assertEqual(regalloc.dump(directory, 'lreg').name, 'unit.cc.lreg')


class CompileUnitTests(unittest.TestCase):
    def test_extern_lines_move_to_the_top(self):
        text = '\t.file 1 "a.c"\nfoo:\n\tlui $2,%hi(g)\n\t.extern g,4\n\t.extern h,8'
        lines = compile_unit.hoist_externs(text).split('\n')
        self.assertEqual(lines[:2], ['\t.extern g,4', '\t.extern h,8'])
        self.assertEqual(len(lines), 5)

    def test_text_without_externs_is_unchanged(self):
        self.assertEqual(compile_unit.hoist_externs('a\nb'), 'a\nb')

    SPLAT = ['.align 3\n', 'glabel func_00100000\n', '    /* 80 00100000 3000BD27 */  addiu      $sp, $sp, 0x30\n',
             '  .L00100004:\n', '    /* 84 00100004 00000000 */  nop\n', '.size func_00100000, . - func_00100000\n']

    def test_include_asm_marker_becomes_the_splat_function(self):
        expanded = compile_unit.expand_include_asm('foo:\n\t.include_asm 0x100000\nbar:', {0x100000: self.SPLAT}).split('\n')
        self.assertEqual(expanded[expanded.index('func_00100000:') + 1], '\taddiu      $sp, $sp, 0x30')

    def test_included_assembly_keeps_its_delay_slots(self):
        expanded = compile_unit.expand_include_asm('\t.include_asm 0x100000', {0x100000: self.SPLAT}).split('\n')
        self.assertEqual((expanded[0], expanded[-1]), ('\t.set\tnoreorder', '\t.set\treorder'))

    def test_included_assembly_drops_comments_and_sizes(self):
        expanded = compile_unit.expand_include_asm('\t.include_asm 0x100000', {0x100000: self.SPLAT})
        self.assertFalse(any(token in expanded for token in ('/*', '.size')))

    def test_included_local_label_stays_a_label(self):
        self.assertIn('\n.L00100004:\n', compile_unit.expand_include_asm('\t.include_asm 0x100000', {0x100000: self.SPLAT}))

    def test_include_asm_of_an_unknown_address_raises(self):
        with self.assertRaises(KeyError):
            compile_unit.expand_include_asm('\t.include_asm 0x100008', {0x100000: self.SPLAT})

    def test_assembly_without_marker_is_unchanged(self):
        self.assertEqual(compile_unit.expand_include_asm('a\nb', {}), 'a\nb')

    def test_vadda_is_written_as_its_word(self):
        lines = ['glabel f\n', '    /* 80 00100000 BC12E04B */  vadda.xyzw $ACC, $vf0, $vf2\n']
        self.assertIn('\t.word\t0x4be012bc', compile_unit.splat_for_ps2eeas(lines).split('\n'))

    def test_c1_is_written_as_its_word(self):
        lines = ['glabel f\n', '    /* 80 00100000 44030046 */  c1         0x344\n']
        self.assertIn('\t.word\t0x46000344', compile_unit.splat_for_ps2eeas(lines).split('\n'))


def code_items(text):
    return [re.sub(r'\s+', ' ', make_whole_files.code_only(item)).strip() for item in make_whole_files.split_items(text)
            if make_whole_files.code_only(item).strip()]


class MakeWholeFilesTests(unittest.TestCase):
    MANIFEST = {0x100000: ('First', 8, 'module/First.cpp'), 0x100010: ('Second', 8, 'module/Second.cpp'),
                0x100020: ('Third', 8, 'module/Third.c')}

    def build(self, sources, functions=(0x100000, 0x100008, 0x100010), language=None):
        return make_whole_files.build_whole_file(0x100000, 0x100030, list(functions), self.MANIFEST, read_source=sources.__getitem__, language=language)

    def test_items_split_at_top_level(self):
        items = make_whole_files.split_items('#include "a.h"\nstruct S { int a; };\nint f(S *s) { return s->a; }\nextern int g;\n')
        self.assertEqual([make_whole_files.classify(item) for item in items],
                         [('preprocessor', '#include "a.h"'), ('type', 'S'), ('function', 'f'), ('declaration', 'g')])

    def test_extern_c_block_opens_into_prefixed_declarations(self):
        text = make_whole_files.flatten_extern_c('extern "C" {\nvoid f(int);\nextern int g;\n}\n')
        self.assertEqual(code_items(text), ['extern "C" void f(int);', 'extern "C" int g;'])

    def test_extern_c_block_keeps_a_variable_definition_in_a_block(self):
        text = make_whole_files.flatten_extern_c('extern "C" {\nint h;\n}\n')
        self.assertEqual(code_items(text), ['extern "C" { int h; }'])

    def test_extern_c_block_leaves_a_static_function_unprefixed(self):
        text = make_whole_files.flatten_extern_c('extern "C" {\nstatic inline int f(int x) { return x; }\n}\n')
        self.assertEqual(code_items(text), ['static inline int f(int x) { return x; }'])

    def test_extern_c_prefix_goes_after_leading_comments(self):
        text = make_whole_files.flatten_extern_c('extern "C" {\n// note\nvoid f(void);\n}\n')
        self.assertIn('// note\nextern "C" void f(void);', text)

    def test_header_types_follows_includes(self):
        with tempfile.TemporaryDirectory() as directory:
            with open(os.path.join(directory, 'outer.h'), 'w') as handle:
                handle.write('#include "inner.h"\nstruct OUTER;\nclass KEPT : public INNER { int x; };\n')
            with open(os.path.join(directory, 'inner.h'), 'w') as handle:
                handle.write('struct INNER { int y; };\n')
            self.assertEqual(make_whole_files.header_types({'outer.h'}, directory), {'KEPT', 'INNER'})

    def test_local_struct_named_like_a_shared_header_type_is_renamed(self):
        sources = {'module/First.cpp': 'struct SO { int x; };\nvoid First(SO *so) { so->x = 0; }\n',
                   'module/Second.cpp': '#include "so.h"\nvoid Second() { }\n'}
        _, _, notes = make_whole_files.build_whole_file(0x100000, 0x100030, [0x100000, 0x100010], self.MANIFEST,
                                                        read_source=sources.__getitem__)
        self.assertIn('SO -> SO_100000', notes)

    def test_rename_mode_separates_a_declaration_with_other_linkage(self):
        sources = {'module/First.cpp': 'extern "C" float g(float);\nvoid First() { g(0); }\n',
                   'module/Second.cpp': 'float g(float);\nvoid Second() { g(0); }\n'}
        _, _, notes = make_whole_files.build_whole_file(0x100000, 0x100030, [0x100000, 0x100010], self.MANIFEST,
                                                        read_source=sources.__getitem__, rename_declarations=True)
        self.assertIn('declaration g -> g_100010', notes)

    def test_rename_mode_separates_a_c_declaration_of_a_mangled_name(self):
        sources = {'module/First.cpp': 'float g(float);\nvoid First() { g(0); }\n',
                   'module/Second.cpp': 'extern "C" float g__Ff(float);\nvoid Second() { g__Ff(0); }\n'}
        _, text, _ = make_whole_files.build_whole_file(0x100000, 0x100030, [0x100000, 0x100010], self.MANIFEST,
                                                       read_source=sources.__getitem__, rename_declarations=True)
        self.assertIn('g__Ff_100010(0)', text)

    def test_rename_mode_prefixes_a_mangled_operator_name(self):
        sources = {'module/First.cpp': 'void First() { }\n',
                   'module/Second.cpp': 'extern "C" int __as__4CRefRC4CRef(int, void *);\nvoid Second() { __as__4CRefRC4CRef(0, 0); }\n'}
        _, text, _ = make_whole_files.build_whole_file(0x100000, 0x100030, [0x100000, 0x100010], self.MANIFEST,
                                                       read_source=sources.__getitem__, rename_declarations=True)
        self.assertIn('c100010__as__4CRefRC4CRef(0, 0)', text)

    def test_rename_mode_separates_a_differing_declaration_inside_extern_c(self):
        sources = {'module/First.cpp': 'void g(int *);\nvoid First() { g(0); }\n',
                   'module/Second.cpp': 'extern "C" {\nvoid g(char *);\n}\nvoid Second() { g(0); }\n'}
        _, text, notes = make_whole_files.build_whole_file(0x100000, 0x100030, [0x100000, 0x100010], self.MANIFEST,
                                                           read_source=sources.__getitem__, rename_declarations=True)
        self.assertIn('declaration g -> g_100010', notes)

    def test_semicolon_in_a_comment_does_not_end_an_item(self):
        self.assertEqual(len(make_whole_files.split_items('/* a; b */ extern int g;\n')), 1)

    def test_rename_skips_comments_and_longer_names(self):
        self.assertEqual(make_whole_files.rename('VT *x; /* VT */ VTable y;', 'VT', 'VT_1'), 'VT_1 *x; /* VT */ VTable y;')

    def test_unmatched_function_becomes_include_asm(self):
        _, text, _ = self.build({'module/First.cpp': 'void First() {}\n', 'module/Second.cpp': 'void Second() {}\n'})
        self.assertLess(text.index('void First'), text.index('INCLUDE_ASM(0X100008);'))

    def test_include_asm_header_is_added(self):
        _, text, _ = self.build({'module/First.cpp': 'void First() {}\n', 'module/Second.cpp': 'void Second() {}\n'})
        self.assertIn('#include "include_asm.h"', text)

    def test_identical_declaration_is_kept_once(self):
        _, text, _ = self.build({'module/First.cpp': 'extern int g;\nvoid First() { g = 1; }\n', 'module/Second.cpp': 'extern int g;\nvoid Second() { g = 2; }\n'})
        self.assertEqual(text.count('extern int g;'), 1)

    def test_differing_struct_takes_the_address_suffix(self):
        _, text, notes = self.build({'module/First.cpp': 'struct S { int a; };\nvoid First(S *s) {}\n', 'module/Second.cpp': 'struct S { char b; };\nvoid Second(S *s) {}\n'})
        self.assertIn('void Second(S_100010 *s)', text)

    def test_includes_go_to_the_top_once(self):
        _, text, _ = self.build({'module/First.cpp': '#include "sly2.h"\nvoid First() {}\n', 'module/Second.cpp': '#include "sly2.h"\nvoid Second() {}\n'})
        self.assertEqual(text.count('#include "sly2.h"'), 1)

    def test_c_source_in_a_cpp_file_keeps_c_linkage(self):
        sources = {'module/First.cpp': 'void First() {}\n', 'module/Third.c': 'void Third() {}\n'}
        _, text, _ = self.build(sources, functions=(0x100000, 0x100020))
        self.assertIn('extern "C" {\nvoid Third() {}\n}', text)

    def test_all_c_sources_make_a_c_file(self):
        language, _, _ = self.build({'module/Third.c': 'void Third() {}\n'}, functions=(0x100020,))
        self.assertEqual(language, 'c')

    def test_c_file_spells_linkage_as_c(self):
        self.assertEqual(make_whole_files.to_c('extern "C" int f(void);'), 'extern int f(void);')

    def test_m2c_unk_becomes_s32(self):
        self.assertEqual(make_whole_files.clean_text('M2C_UNK f(M2C_UNK *a);\n'), 's32 f(s32 *a);\n')

    def test_resolve_drops_the_later_conflicting_declaration(self):
        text = 'extern int g;\nextern char g;\nvoid f() {}\n'
        def compile_source(source, language):
            if 'extern char g;' in source:
                return False, 'x.cpp:2: conflicting types for `char g\'\nx.cpp:1: previous declaration as `int g\''
            return True, ''
        resolved, notes, error = make_whole_files.resolve(text, 'c++', compile_source)
        self.assertEqual((make_whole_files.tidy(resolved), error), ('extern int g;\n\nvoid f() {}\n', None))

    def test_resolve_stops_on_another_error(self):
        _, _, error = make_whole_files.resolve('void f() { x; }\n', 'c++', lambda source, language: (False, 'x.cpp:1: `x\' undeclared'))
        self.assertIn('undeclared', error)

    def test_only_the_sony_list_picks_another_assembler(self):
        self.assertIsNone(compile_unit.assembler_for(0xDEADBEEF))

    def test_sony_01_list_picks_its_own_compiler(self):
        listed = compile_unit.sony_01_functions()
        self.assertTrue(listed)
        for address in listed:
            self.assertEqual(compile_unit.assembler_for(address), 'sony29-01')

    def test_a_function_is_never_on_both_sony_lists(self):
        self.assertFalse(compile_unit.sony_01_functions() & compile_unit.sony_functions())

    def test_sony_01_without_a_runner_says_what_is_missing(self):
        original = compile_unit.linux_runner
        compile_unit.linux_runner = lambda: None
        try:
            with tempfile.TemporaryDirectory() as directory:
                source = os.path.join(directory, 'f.cpp')
                with open(source, 'w') as handle:
                    handle.write('int f() { return 1; }\n')
                ok, message = compile_unit.compile_object('c++', source, os.path.join(directory, 'f.o'), assembler='sony29-01')
        finally:
            compile_unit.linux_runner = original
        self.assertFalse(ok)
        self.assertRegex(message, r'EE_LINUX_RUNNER|not installed')

    def test_a_docker_runner_is_recognised_and_an_override_is_not(self):
        self.assertTrue(compile_unit.runner_is_docker(['/usr/bin/docker', 'run', '--rm']))
        self.assertFalse(compile_unit.runner_is_docker([]))
        self.assertFalse(compile_unit.runner_is_docker(['qemu-i386']))

    def test_sony_list_wins_over_every_other_list(self):
        listed = compile_unit.sony_functions()
        self.assertTrue(all(isinstance(address, int) for address in listed))
        if listed:
            self.assertEqual(compile_unit.assembler_for(next(iter(listed))), 'sony29')



class WholeFileRecordTests(unittest.TestCase):
    """The whole file as the only record of its functions: landing one (make_whole_files.insert_function, land), cutting one out of the
    whole object (cut_function), and the src/MANIFEST.tsv rows of export_src.py. Synthetic sources and objects only."""
    WHOLE = ('// SPDX-License-Identifier: GPL-3.0-or-later\n#include "sly2.h"\n#include "include_asm.h"\n\n'
             'struct S { int a; };\n\nvoid First(S *s) { s->a = 1; }\n\nINCLUDE_ASM(0x100010); // a comment\n\nINCLUDE_ASM(0X100020);\n')

    def test_marker_matches_any_spelling_of_the_address(self):
        marker = make_whole_files.include_asm_marker(0x100010)
        self.assertTrue(all(marker.search(text) for text in ('INCLUDE_ASM(0x100010);\n', 'INCLUDE_ASM(0X00100010); // x\n', 'INCLUDE_ASM(0x10001a);'.replace('a', '0'))))

    def test_marker_does_not_match_another_address(self):
        self.assertIsNone(make_whole_files.include_asm_marker(0x100010).search('INCLUDE_ASM(0x1000100);\n'))

    def test_whole_file_of_finds_the_range(self):
        self.assertEqual(make_whole_files.whole_file_of(0x100018, [(0x100000, 0x100030, 'm/a.cpp')]), (0x100000, 0x100030, 'm/a.cpp'))
        self.assertIsNone(make_whole_files.whole_file_of(0x100030, [(0x100000, 0x100030, 'm/a.cpp')]))

    def insert(self, source, address=0x100010, source_is_c=False, whole=None):
        return make_whole_files.insert_function(whole or self.WHOLE, address, source, source_is_c, 'c++')

    def test_landing_replaces_the_include_asm_line(self):
        text, _ = self.insert('void Second() {}\n')
        self.assertNotIn('0x100010', text)
        self.assertLess(text.index('void Second() {}'), text.index('INCLUDE_ASM(0X100020);'))

    def test_landing_drops_an_item_written_before(self):
        text, _ = self.insert('struct S { int a; };\nvoid Second(S *s) { s->a = 2; }\n')
        self.assertEqual(text.count('struct S {'), 1)

    def test_landing_renames_a_struct_defined_differently(self):
        text, notes = self.insert('struct S { char b; };\nvoid Second(S *s) { s->b = 2; }\n')
        self.assertIn('void Second(S_100010 *s)', text)

    def test_landing_adds_a_new_include_after_the_others(self):
        text, _ = self.insert('#include "m2c_macros.h"\nvoid Second() {}\n')
        self.assertIn('#include "include_asm.h"\n#include "m2c_macros.h"\n', text)

    def test_landing_keeps_c_linkage_of_a_c_source(self):
        text, _ = self.insert('void Second() {}\n', source_is_c=True)
        self.assertIn('extern "C" {\nvoid Second() {}\n}', text)

    def test_landing_the_last_include_asm_drops_its_header(self):
        whole = self.WHOLE.replace('\nINCLUDE_ASM(0X100020);\n', '')
        text, _ = self.insert('void Second() {}\n', whole=whole)
        self.assertNotIn('include_asm.h', text)

    def test_landing_without_the_line_raises(self):
        with self.assertRaises(ValueError):
            self.insert('void Second() {}\n', address=0x100018)

    def land(self, prove_result, vu0_listed=False, folder_out=None, movables_listed=None):
        import tempfile
        folder = tempfile.mkdtemp()
        self.addCleanup(__import__('shutil').rmtree, folder)
        os.makedirs(os.path.join(folder, 'src', 'm'))
        if vu0_listed:
            os.makedirs(os.path.join(folder, 'config', 'us'))
            open(os.path.join(folder, 'config', 'us', 'vu0_regs.txt'), 'w').write('# list\n0x100010\n')
        if movables_listed is not None:
            os.makedirs(os.path.join(folder, 'config', 'us'), exist_ok=True)
            open(os.path.join(folder, 'config', 'us', 'move_movables.txt'), 'w').write(movables_listed)
        if folder_out is not None:
            folder_out.append(folder)
        whole_path, source = os.path.join(folder, 'src', 'm', 'a.cpp'), os.path.join(folder, '100010.cpp')
        open(whole_path, 'w').write(self.WHOLE)
        open(source, 'w').write('void Second() {}\n')
        old = make_whole_files.ROOT
        make_whole_files.ROOT = folder
        try:
            result = make_whole_files.land(0x100010, source, [(0x100000, 0x100030, 'm/a.cpp')],
                                           compile_source=lambda text, language: (True, ''), prove=lambda: prove_result)
        finally:
            make_whole_files.ROOT = old
        return result, open(whole_path).read()

    def test_land_writes_the_file_when_the_range_proves(self):
        (ok, _, _), text = self.land(None)
        self.assertTrue(ok and 'void Second() {}' in text)

    def test_land_gives_the_whole_file_the_vu0_flag_of_its_function(self):
        folders = []
        (ok, _, _), _ = self.land(None, vu0_listed=True, folder_out=folders)
        listed = open(os.path.join(folders[0], 'config', 'us', 'vu0_regs.txt')).read().split()
        self.assertEqual((ok, listed[-1]), (True, '0x100000'))

    def test_land_gives_the_whole_file_the_movables_flag_of_its_function(self):
        folders = []
        (ok, message, _), _ = self.land(None, movables_listed='# list\n0x100010\n', folder_out=folders)
        listed = open(os.path.join(folders[0], 'config', 'us', 'move_movables.txt')).read().split('\n')
        self.assertEqual((ok, listed[-2].split()[0]), (True, '0x100000'))
        self.assertIn('-fmove-all-movables', message)

    def test_land_keeps_the_movables_list_when_the_file_already_has_the_flag(self):
        folders = []
        (ok, _, _), _ = self.land(None, movables_listed='# list\n0x100000\n', folder_out=folders)
        self.assertEqual((ok, open(os.path.join(folders[0], 'config', 'us', 'move_movables.txt')).read()), (True, '# list\n0x100000\n'))

    def test_land_leaves_the_movables_list_when_the_range_differs(self):
        folders = []
        self.land('bytes differ at 0X100014', movables_listed='# list\n0x100010\n', folder_out=folders)
        self.assertEqual(open(os.path.join(folders[0], 'config', 'us', 'move_movables.txt')).read(), '# list\n0x100010\n')

    def test_land_leaves_the_vu0_list_when_the_range_differs(self):
        folders = []
        self.land('bytes differ at 0X100014', vu0_listed=True, folder_out=folders)
        self.assertEqual(open(os.path.join(folders[0], 'config', 'us', 'vu0_regs.txt')).read(), '# list\n0x100010\n')

    def test_land_leaves_the_file_when_the_range_differs(self):
        (ok, message, _), text = self.land('bytes differ at 0X100014')
        self.assertEqual((ok, text), (False, self.WHOLE))
        self.assertIn('bytes differ', message)

    def whole_object(self):
        import tempfile
        folder = tempfile.mkdtemp()
        self.addCleanup(__import__('shutil').rmtree, folder)
        path = os.path.join(folder, 'whole.o')
        # three functions of 16 bytes; the second calls the third and an undefined name
        symbols = [('', 0, 0, 3), ('gcc2_compiled.', 0, 0, 0), ('Alpha', 0x0, 16, 2), ('Beta', 0x10, 16, 2), ('Gamma', 0x20, 16, 2), ('ext', 0, 0, 0x10)]
        code = b''.join(value.to_bytes(4, 'little') for value in range(1, 13))
        make_whole_files.write_object(path, code, symbols, 5, [(0x14, 5, 4), (0x18, 6, 4), (0x24, 6, 4)])
        return folder, path

    def test_function_symbols_leave_out_the_compiler_marker(self):
        _, path = self.whole_object()
        self.assertEqual(make_whole_files.function_symbols(path), {0x0: 'Alpha', 0x10: 'Beta', 0x20: 'Gamma'})

    def test_cut_keeps_only_the_function(self):
        from elftools.elf.elffile import ELFFile
        folder, path = self.whole_object()
        cut, _ = make_whole_files.cut_function(path, 0x10, os.path.join(folder, 'cut.o'))
        with open(cut, 'rb') as handle:
            self.assertEqual(ELFFile(handle).get_section_by_name('.text').data(), b''.join(value.to_bytes(4, 'little') for value in range(5, 9)))

    def test_cut_moves_the_relocations_to_the_function(self):
        from elftools.elf.elffile import ELFFile
        folder, path = self.whole_object()
        cut, _ = make_whole_files.cut_function(path, 0x10, os.path.join(folder, 'cut.o'))
        with open(cut, 'rb') as handle:
            elf = ELFFile(handle)
            symbols = elf.get_section_by_name('.symtab')
            found = [(relocation['r_offset'], symbols.get_symbol(relocation['r_info_sym']).name) for relocation in elf.get_section_by_name('.rel.text').iter_relocations()]
        self.assertEqual(found, [(0x4, 'Gamma'), (0x8, 'ext')])

    def test_cut_makes_a_called_function_of_the_file_an_undefined_name_with_its_offset(self):
        folder, path = self.whole_object()
        _, outside = make_whole_files.cut_function(path, 0x10, os.path.join(folder, 'cut.o'))
        self.assertEqual(outside, {'Gamma': 0x20})

    def whole_object_with_rodata(self):
        import tempfile
        folder = tempfile.mkdtemp()
        self.addCleanup(__import__('shutil').rmtree, folder)
        path = os.path.join(folder, 'whole.o')
        # Beta reads .rodata through a hi/lo pair; .rodata holds a jump table entry into Beta (0x18) and one into Gamma (0x24)
        symbols = [('', 0, 0, 3), ('', 0, 0, 3, 6), ('Alpha', 0x0, 16, 2), ('Beta', 0x10, 16, 2), ('Gamma', 0x20, 16, 2)]
        code = b''.join(value.to_bytes(4, 'little') for value in range(1, 13))
        rodata = (b''.join(value.to_bytes(4, 'little') for value in (0x18, 0x24, 0x3F800000, 0)), 16, [(0x0, 1, 2), (0x4, 1, 2)])
        make_whole_files.write_object(path, code, symbols, 6, [(0x14, 2, 5), (0x18, 2, 6)], rodata=rodata)
        return folder, path

    def test_cut_points_a_rodata_read_at_the_carried_rodata(self):
        from elftools.elf.elffile import ELFFile
        folder, path = self.whole_object_with_rodata()
        cut, _ = make_whole_files.cut_function(path, 0x10, os.path.join(folder, 'cut.o'))
        with open(cut, 'rb') as handle:
            elf = ELFFile(handle)
            symbols = elf.get_section_by_name('.symtab')
            found = [elf.get_section(symbols.get_symbol(relocation['r_info_sym'])['st_shndx']).name
                     for relocation in elf.get_section_by_name('.rel.text').iter_relocations()]
        self.assertEqual(found, ['.rodata', '.rodata'])

    def test_cut_rebases_the_jump_table_entry_into_the_function_only(self):
        from elftools.elf.elffile import ELFFile
        folder, path = self.whole_object_with_rodata()
        cut, _ = make_whole_files.cut_function(path, 0x10, os.path.join(folder, 'cut.o'))
        with open(cut, 'rb') as handle:
            elf = ELFFile(handle)
            words = [int.from_bytes(elf.get_section_by_name('.rodata').data()[at:at + 4], 'little') for at in (0, 4)]
            relocated = [relocation['r_offset'] for relocation in elf.get_section_by_name('.rel.rodata').iter_relocations()]
        self.assertEqual((words, relocated), ([0x8, 0x24], [0x0]))

    def test_cut_at_no_function_raises(self):
        folder, path = self.whole_object()
        with self.assertRaises(ValueError):
            make_whole_files.cut_function(path, 0x8, os.path.join(folder, 'cut.o'))

    REGISTRY = [{'address': '0x100000', 'name': 'First', 'size': '8', 'status': 'matched', 'source': 'fn/100000.cpp'},
                {'address': '0x100010', 'name': 'Second', 'size': '8', 'status': 'matched', 'source': 'fn/100010.cpp'},
                {'address': '0x200000', 'name': 'func_00200000', 'size': '8', 'status': 'matched', 'source': 'fn/200000.c'},
                {'address': '0x200010', 'name': 'Other', 'size': '8', 'status': 'tried', 'source': ''}]
    SOURCES = {'fn/100000.cpp': 'struct S;\nvoid First(S *s) {}\n', 'fn/100010.cpp': 'void Second() {}\n', 'fn/200000.c': 'void f(void) {}\n'}

    def rows(self, whole_text):
        return export_src.manifest_rows(self.REGISTRY, {0x200000: 'mod'}, [(0x100000, 0x100030, 'm/a.cpp')], {'m/a.cpp': whole_text},
                                        read_source=self.SOURCES.get)

    def test_a_function_inside_a_whole_file_is_recorded_by_the_file(self):
        rows, _, _ = self.rows('void First() {}\nvoid Second() {}\n')
        self.assertEqual([(row['file'], row['whole_file'], row['symbol']) for row in rows if row['address'] == '0X100000'], [('m/a.cpp', 'm/a.cpp', 'First')])

    def test_a_function_inside_a_whole_file_gets_no_copy(self):
        _, copies, _ = self.rows('void First() {}\nvoid Second() {}\n')
        self.assertEqual(copies, [('fn/200000.c', 'mod/fun_00200000.c')])

    def test_a_function_outside_whole_files_keeps_its_row(self):
        rows, _, _ = self.rows('')
        self.assertIn({'address': '0X200000', 'name': 'func_00200000', 'size': '8', 'file': 'mod/fun_00200000.c', 'whole_file': '', 'symbol': '',
                       'layer': layers.layer_function()(0x200000)}, rows)

    def test_a_match_its_whole_file_still_includes_from_assembly_is_not_published(self):
        rows, _, unlanded = self.rows('void First() {}\nINCLUDE_ASM(0x100010);\n')
        self.assertEqual(([row['address'] for row in unlanded], '0X100010' in [row['address'] for row in rows]), (['0x100010'], False))

    def test_names_that_differ_only_in_case_do_not_share_a_file(self):
        registry = [{'address': '0x200000', 'name': 'Foo', 'size': '8', 'status': 'matched', 'source': 'a.c'},
                    {'address': '0x200008', 'name': 'foo', 'size': '8', 'status': 'matched', 'source': 'b.c'}]
        _, copies, _ = export_src.manifest_rows(registry, {}, [], {}, read_source=lambda path: None)
        self.assertEqual([destination for _, destination in copies], ['unsorted/Foo.c', 'unsorted/foo_200008.c'])

    def test_source_symbol_prefers_the_registry_name(self):
        self.assertEqual(export_src.source_symbol('static int helper() { return 1; }\nint Name__Fi(int a) { return a; }\nint Name() { return 0; }\n', 'Name'), 'Name')

    def test_source_symbol_falls_back_to_the_last_definition(self):
        self.assertEqual(export_src.source_symbol('int Helper() { return 1; }\nint Real() { return 0; }\n', 'func_00100000'), 'Real')

    def test_source_symbol_of_globals_only_is_the_static_initializer(self):
        source = 'struct H { int n; H(const H &h); };\ninline H::H(const H &h) { n = h.n; }\nextern H T;\nH B_002DD548(T);\n'
        self.assertEqual(export_src.source_symbol(source, 'InitStaticBitmapB'), '__static_initialization_and_destruction_0')

    def test_check_unit_reads_the_first_four_manifest_columns(self):
        import tempfile
        with tempfile.NamedTemporaryFile('w', suffix='.tsv', delete=False) as handle:
            handle.write('address\tname\tsize\tfile\twhole_file\tsymbol\n0X100000\tFirst\t8\tm/a.cpp\tm/a.cpp\tFirst\n')
        self.addCleanup(os.remove, handle.name)
        self.assertEqual(check_unit.rows(handle.name, 4), [['0X100000', 'First', '8', 'm/a.cpp']])


class PermuteMarkedTests(unittest.TestCase):
    def test_all_orders_up_to_five(self):
        self.assertEqual(len(permute.sampled_orders(3, 10)), 5)

    def test_sample_is_distinct_and_seeded(self):
        first = permute.sampled_orders(7, 10)
        self.assertEqual(len(set(first)), 10)
        self.assertEqual(first, permute.sampled_orders(7, 10))

    def test_neighbours_are_distinct_and_exclude_the_order(self):
        around = permute.neighbours((0, 1, 2, 3))
        self.assertEqual(len(around), len(set(around)))
        self.assertNotIn((0, 1, 2, 3), around)
        self.assertIn((1, 0, 2, 3), around)
        self.assertIn((1, 2, 3, 0), around)

    def test_climb_finds_a_reversed_order_one_step_at_a_time(self):
        target = (3, 1, 4, 0, 2, 5, 6)
        statements = [str(index) for index in range(7)]
        lines = ['x'] * 7
        slots = list(range(7))
        original = permute.judge
        permute.judge = lambda address, text, lang: sum(1 for position, value in enumerate(text.split('\n')) if int(value) != target[position]) if text != 'x' else 99
        try:
            score, order, used = permute.climb('0x0', lines, slots, statements, tuple(range(7)), 7, 2000, 2, 'c++')
        finally:
            permute.judge = original
        self.assertEqual((score, order), (0, target))
        self.assertGreater(used, 0)

    def test_marker_needs_the_trailing_comment(self):
        self.assertTrue(permute.MARK.search('    x->a = 1; //P'))
        self.assertFalse(permute.MARK.search('    x->a = 1; // P in the middle //P later'))
        self.assertFalse(permute.MARK.search('    x->a = 1;'))



class RulesTests(unittest.TestCase):
    def labels(self, source):
        return [label for label, _ in rules.edits(source).values()]

    def test_early_return_split_gives_each_arm_its_own_return(self):
        source = ('int Read(S *stream)\n{\n    int result;\n    int remaining = stream->remaining;\n    if (remaining < 2) {\n        Fill(stream);\n'
                  '        result = stream->value;\n    } else {\n        result = stream->cursor[0];\n        stream->remaining = remaining - 2;\n    }\n    return result;\n}\n')
        edited = dict((label, text) for text, (label, _) in rules.edits(source).items())
        then_first, else_first = edited['early_return_split then-first'], edited['early_return_split else-first']
        self.assertNotIn('    int result;\n', then_first)
        self.assertIn('return stream->value;', then_first)
        self.assertIn('int result = stream->cursor[0];', then_first)
        self.assertIn('if (remaining >= 2) {', else_first)

    def test_scalar_buffer_becomes_a_scalar_and_its_address(self):
        edited = list(rules.scalar_buffer('void f()\n{\n    short value[16 / sizeof(short)] __attribute__((aligned(16)));\n    Read(2, value);\n    use(value[0]);\n}\n'))
        self.assertEqual(len(edited), 1)
        self.assertIn('    short value;\n', edited[0][1])
        self.assertIn('Read(2, &value);', edited[0][1])
        self.assertIn('use(value);', edited[0][1])

    def test_chained_store_joins_stores_of_one_constant(self):
        edited = [text for _, text in rules.chained_store('void f(G *g)\n{\n    g->a = -1.0f;\n    g->b = 0;\n    g->c = -1.0f;\n}\n')]
        self.assertTrue(any('g->a = g->c = -1.0f;' in text and 'g->c = -1.0f;\n}' not in text for text in edited))
        self.assertTrue(any('g->c = g->a = -1.0f;' in text for text in edited))

    def test_index_first_rewrites_an_address_of_an_element(self):
        edited = rules.edits('void f(int i) { g(&table[i]); }')
        self.assertTrue(any('(unsigned)(table)' in text and '(i) * sizeof' in text for text in edited))

    def test_constify_marks_a_read_only_symbol(self):
        edited = list(rules.constify('extern float RO_002A1000;\nextern int D_00001234;\n'))
        self.assertEqual(edited[0][1], 'extern const float RO_002A1000;\nextern int D_00001234;\n')

    def test_constify_leaves_a_const_symbol(self):
        self.assertEqual(list(rules.constify('extern const float RO_002A1000;\n')), [])

    def test_long_long_becomes_long(self):
        self.assertEqual(list(rules.long_long('long long x;'))[0][1], 'long x;')

    def test_call_arguments_drops_appends_and_keeps_declaration_and_calls_in_step(self):
        source = 'extern "C" void Callee(int a);\nvoid F(int one, int two) {\n    Callee(one);\n}\n'
        edited = rules.edits(source)
        appended = [text for text in edited if 'void Callee(int a, int)' in text and 'Callee(one, two)' in text]
        dropped = [text for text in edited if 'void Callee(void)' in text and 'Callee()' in text]
        self.assertTrue(appended)
        self.assertTrue(dropped)

    def test_missing_parameter_inserts_a_dummy_at_a_skipped_register(self):
        edited = list(rules.missing_parameter('int F(int arg0, int arg1, int arg3) {\n    return arg3;\n}\n'))
        self.assertEqual(edited[0][1], 'int F(int arg0, int arg1, int unused_arg2, int arg3) {\n    return arg3;\n}\n')

    def test_missing_parameter_adds_a_leading_dummy_for_a_first_parameter_arg1(self):
        edited = list(rules.missing_parameter('void F(int arg1) {\n}\n'))
        self.assertEqual(edited[0][1], 'void F(int unused_arg0, int arg1) {\n}\n')

    def test_missing_parameter_leaves_a_complete_or_float_signature(self):
        self.assertEqual(list(rules.missing_parameter('void F(int arg0, int arg1) {\n}\n')), [])
        self.assertEqual(list(rules.missing_parameter('void F(float arg0, int arg2) {\n}\n')), [])

    def test_vcall_object_drops_the_trailing_object_argument(self):
        source = ('struct VT { char pad[4]; short delta; short unused; void (*fn)(void *, int, void *); };\n'
                  'struct Obj { char pad[12]; VT *vt; };\n'
                  'void F(Obj *obj) {\n    obj->vt->fn((char *)obj + obj->vt->delta, 5, obj);\n}\n')
        edited = list(rules.vcall_object(source))
        self.assertEqual(len(edited), 1)
        self.assertIn('void (*fn)(void *, int);', edited[0][1])
        self.assertIn('obj->vt->fn((char *)obj + obj->vt->delta, 5);', edited[0][1])

    def test_vcall_object_leaves_a_call_whose_last_argument_is_not_the_object(self):
        source = ('struct VT { void (*fn)(void *, int, void *); };\nvoid F(VT *vt, char *p, char *q) {\n    vt->fn(p, 5, q);\n}\n')
        self.assertEqual(list(rules.vcall_object(source)), [])

    def test_global_array_declares_the_global_as_an_array_and_reads_its_first_element(self):
        edited = list(rules.global_array('extern float g_2dded0;\nfloat F(void) {\n    return g_2dded0 + 1.0f;\n}\n'))
        self.assertEqual(edited[0][1], 'extern float g_2dded0[];\nfloat F(void) {\n    return g_2dded0[0] + 1.0f;\n}\n')

    def test_float_position_moves_a_float_parameter_in_declaration_and_calls(self):
        source = 'extern "C" void Callee(int a, float b, int c);\nvoid F(int x, int y) {\n    Callee(x, 1.0f, y);\n}\n'
        edited = rules.edits(source)
        self.assertTrue(any('Callee(float b, int a, int c)' in text and 'Callee(1.0f, x, y)' in text for text in edited))

    def test_index_loop_rebuilds_the_indexed_loop(self):
        source = ('void F(int *arr, int n) {\n    int i;\n    int *p;\n    i = 0;\n    if (n > 0) {\n        p = arr;\n        do {\n'
                  '            *p = i;\n            i += 1;\n            p += 4;\n        } while (i < n);\n    }\n}\n')
        edited = list(rules.index_loop(source))
        self.assertEqual(len(edited), 1)
        self.assertIn('for (i = 0; i < n; i++)', edited[0][1])
        self.assertIn('p = arr + i * 4;', edited[0][1])
        self.assertNotIn('do {', edited[0][1])

    def test_by_value_returns_the_class_instead_of_the_pointer(self):
        source = 'struct CRef { int a; };\nCRef *Op(CRef *pret, int x) {\n    pret->a = x;\n    return pret;\n}\n'
        edited = list(rules.by_value(source))[0][1]
        self.assertIn('CRef Op(int x) return __ret', edited)
        self.assertIn('__ret.a = x;', edited)
        self.assertIn('~CRef();', edited)

    def test_a_source_without_a_shape_gives_no_edit_and_no_error(self):
        self.assertEqual(rules.edits('int main() { return 0; }'), {})


class RecordScanTests(unittest.TestCase):
    def test_a_volatile_on_ordinary_data_is_flagged(self):
        found = record.scan('extern volatile int g_2deb20;\nint f(void) { return g_2deb20; }\n')
        self.assertEqual([what for _, what, _ in found], ['volatile'])

    def test_a_volatile_with_a_reason_marker_is_allowed(self):
        source = 'struct S { volatile int id; };  // volatile-ok: set by the alarm handler 0x239F28\n'
        self.assertEqual(record.scan(source), [])

    def test_a_volatile_marker_without_a_reason_is_flagged(self):
        found = record.scan('struct S { volatile int id; };  // volatile-ok:\n')
        self.assertEqual([what for _, what, _ in found], ['volatile'])

    def test_a_register_variable_is_flagged(self):
        found = record.scan('void f(void) { register QW row asm("vf10"); }\n')
        self.assertEqual([what for _, what, _ in found], ['register pin'])

    def test_a_register_variable_marked_for_render_globset_tree_is_allowed(self):
        source = 'void f(void) { register QW row asm("vf10"); }  // vcallms-abi-ok: 0x1D5808 culling microprogram reads vf10\n'
        self.assertEqual(record.scan(source), [])

    def test_a_register_variable_marked_for_another_function_is_flagged(self):
        source = 'void f(void) { register QW row asm("vf10"); }  // vcallms-abi-ok: 0x13A498 particle filter\n'
        self.assertEqual([what for _, what, _ in record.scan(source)], ['register pin'])

    def test_the_vcallms_statement_marked_for_render_globset_tree_is_allowed(self):
        source = 'void f(void) {\n    asm volatile("vcallms 0x1c0" : : "j"(a));  // vcallms-abi-ok: 0x1D5808 microprogram call\n    asm volatile("cfc2.i $0, $vi0" : "=j"(b));  // vcallms-abi-ok: 0x1D5808 microprogram result\n}\n'
        self.assertEqual(record.scan(source), [])

    def test_the_vcallms_statement_without_the_marker_is_flagged(self):
        source = 'void f(void) {\n    asm volatile("vcallms 0x1c0" : : "j"(a));\n}\n'
        self.assertEqual([what for _, what, _ in record.scan(source)], ['inline asm'])

    def test_another_asm_statement_on_a_marked_line_is_flagged(self):
        source = 'void f(void) {\n    asm volatile("vcallms 0x60" : : "j"(a));  // vcallms-abi-ok: 0x1D5808 not this call\n}\n'
        self.assertEqual([what for _, what, _ in record.scan(source)], ['inline asm'])

    def test_the_marker_of_another_function_does_not_allow_the_vcallms_statement(self):
        source = 'void f(void) {\n    asm volatile("vcallms 0x1c0" : : "j"(a));  // vcallms-abi-ok: 0x13A498 particle filter\n}\n'
        self.assertEqual([what for _, what, _ in record.scan(source)], ['inline asm'])

    def test_a_volatile_pointer_to_a_hardware_register_is_allowed(self):
        self.assertEqual(record.scan('void f(void) { *(volatile unsigned *)0x1000E010 = 1; }\n'), [])

    def test_gcc_spelled_asm_statements_are_inline_asm(self):
        for statement in ('__asm__ __volatile__("");', '__asm__("" : "+r"(x));', 'asm volatile("");', '__asm__ volatile ("");'):
            found = record.scan('void f(int x) {\n    ' + statement + '\n}\n')
            self.assertEqual([what for _, what, _ in found], ['inline asm'], statement)

    def test_a_register_pin_and_an_empty_asm_are_flagged(self):
        pin = record.scan('void f(void) { register int x asm("$6"); }\n')
        empty = record.scan('void f(void) { asm volatile("" : "+r"(x)); }\n')
        self.assertEqual([what for _, what, _ in pin], ['register pin'])
        self.assertEqual([what for _, what, _ in empty], ['inline asm'])

    def test_vu_and_lane_move_asm_are_flagged(self):
        vu = record.scan('void f(void) { asm volatile("lqc2 vf1, 0(%0)" : : "r"(p)); }\n')
        lane = record.scan('void f(void) { asm("mfc1 %0, %1" : "=r"(r) : "f"(x)); }\n')
        self.assertEqual([what for _, what, _ in vu], ['inline asm'])
        self.assertEqual([what for _, what, _ in lane], ['inline asm'])

    def test_the_shared_sqrt_helper_is_allowed(self):
        self.assertEqual(record.scan('float Sqrt(float x) {\n    float r;\n    asm volatile("sqrt.s %0, %1" : "=f"(r) : "f"(x));\n    return r;\n}\n'), [])

    def test_an_asm_label_and_comments_are_not_flagged(self):
        self.assertEqual(record.scan('struct C { C(const C &) asm("C_Copy"); };\n'), [])
        self.assertEqual(record.scan('// a volatile flag would be wrong here\nint x;\n'), [])


class ClaimTests(unittest.TestCase):
    def setUp(self):
        import tempfile
        self.directory = tempfile.mkdtemp()
        self.saved = (claim.LAB, claim.WAVES, claim.RUNS_LOG, claim.fingerprint, claim.fragment_reason, classify_blockers.TABLE)
        claim.LAB = self.directory
        claim.WAVES = os.path.join(self.directory, 'waves')
        claim.RUNS_LOG = os.path.join(self.directory, 'runs.log')
        claim.fingerprint = lambda: 'now'
        claim.fragment_reason = lambda name: None
        classify_blockers.TABLE = os.path.join(self.directory, 'blockers.tsv')

    def tearDown(self):
        import shutil
        claim.LAB, claim.WAVES, claim.RUNS_LOG, claim.fingerprint, claim.fragment_reason, classify_blockers.TABLE = self.saved
        history.configure(self.saved[0])
        status.configure(self.saved[0])
        shutil.rmtree(self.directory)

    def write(self, name, text):
        path = os.path.join(self.directory, name)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, 'w') as handle:
            handle.write(text)

    def test_a_run_from_another_toolchain_is_ignored(self):
        self.write('runs.log', '1\tW1-a\t100000\t0\tdigest\tkept/a.cpp\told\n2\tW1-a\t100000\t5\tdigest\tkept/b.cpp\tnow\n')
        self.assertEqual(claim.runs('W1'), {0x100000: [('W1-a', 5, 'kept/b.cpp')]})

    def honest_paths(self, scored, flagged_paths):
        saved = claim.flagged
        claim.flagged = lambda path, name: path in flagged_paths
        try:
            return [entry[2] for _, entry in claim.honest(scored, 'f')]
        finally:
            claim.flagged = saved

    def test_a_flagged_copy_loses_to_an_agreed_one(self):
        scored = [(0, ('W1-a', 4, 'kept/wrong_call.cpp')), (1, ('W1-a', 9, 'kept/fixed.cpp'))]
        self.assertEqual(self.honest_paths(scored, {'kept/wrong_call.cpp'}), ['kept/fixed.cpp'])

    def test_flagged_copies_are_kept_when_none_agrees(self):
        scored = [(0, ('W1-a', 4, 'kept/a.cpp')), (1, ('W1-a', 9, 'kept/b.cpp'))]
        self.assertEqual(len(self.honest_paths(scored, {'kept/a.cpp', 'kept/b.cpp'})), 2)

    def test_a_flagged_match_is_never_passed_over(self):
        scored = [(0, ('W1-a', 0, 'kept/wrong_call.cpp')), (1, ('W1-a', 9, 'kept/fixed.cpp'))]
        self.assertIn('kept/wrong_call.cpp', self.honest_paths(scored, {'kept/wrong_call.cpp'}))

    def test_a_run_with_no_fingerprint_is_ignored(self):
        self.write('runs.log', '1\tW1-a\t100000\t0\tdigest\tkept/a.cpp\n')
        self.assertEqual(claim.runs('W1'), {})

    def test_the_queue_comes_from_the_registry_and_skips_blockers(self):
        header = 'address\tname\tsize\tstatus\tbest\ttries\tsource\tname_source\toption_name\n'
        rows = ['0x100000\tnear_miss\t64\ttried\t2\t1\t\t\t\n', '0x100100\tno_source\t64\ttried\t1\t1\t\t\t\n',
                '0x100200\tblocked\t64\ttried\t1\t1\t\t\t\n', '0x100300\tfar\t64\ttried\t9\t1\t\t\t\n', '0x100400\tdone\t64\tmatched\t0\t1\t\t\t\n']
        self.write('data/matching/functions.tsv', header + ''.join(rows))
        for address in ('100000', '100200', '100300', '100400'):
            self.write(f'data/matching/src/fn/{address}.cpp', 'int f();\n')
        self.write('blockers.tsv', 'address\tname\tsize\tkind\n0X100200\tblocked\t64\tvu\n')
        import argparse
        claim.init(argparse.Namespace(wave='T', addresses=None, near=2, min_score=1, min_size=0, max_size=1 << 30, budget=10, unlock=None))
        with open(os.path.join(claim.WAVES, 'T', 'wave.json')) as handle:
            self.assertEqual(json.load(handle)['queue'], [0x100000])

    def test_a_walled_function_is_not_queued_unless_an_unlock_is_named(self):
        header = 'address\tname\tsize\tstatus\tbest\ttries\tsource\tname_source\toption_name\n'
        self.write('data/matching/functions.tsv', header + '0x100000\tnear_miss\t64\ttried\t2\t1\t\t\t\n')
        self.write('data/matching/src/fn/100000.cpp', 'int f();\n')
        self.write('config/matching/function_status.tsv', '\t'.join(status.FIELDS) + '\n0x100000\tnear_miss\tsoft\ttie\twhy\tproof\ta lever\t\t\t\n')
        import argparse
        base = dict(wave='T', addresses=None, near=2, min_score=1, min_size=0, max_size=1 << 30, budget=10)
        claim.init(argparse.Namespace(unlock=None, **base))
        with open(os.path.join(claim.WAVES, 'T', 'wave.json')) as handle:
            self.assertEqual(json.load(handle)['queue'], [])
        claim.init(argparse.Namespace(unlock='commit abc', **base))
        with open(os.path.join(claim.WAVES, 'T', 'wave.json')) as handle:
            self.assertEqual(json.load(handle)['queue'], [0x100000])

    def queue_after(self, **overrides):
        import argparse
        arguments = dict(wave='T', addresses=None, near=2, min_score=1, min_size=0, max_size=1 << 30, budget=10, unlock=None)
        arguments.update(overrides)
        claim.init(argparse.Namespace(**arguments))
        with open(os.path.join(claim.WAVES, 'T', 'wave.json')) as handle:
            return json.load(handle)['queue']

    def one_near_miss(self):
        header = 'address\tname\tsize\tstatus\tbest\ttries\tsource\tname_source\toption_name\n'
        self.write('data/matching/functions.tsv', header + '0x100000\tnear_miss\t64\ttried\t2\t1\t\t\t\n')
        self.write('data/matching/src/fn/100000.cpp', 'int f();\n')

    def test_a_function_the_history_calls_exhausted_is_not_queued_unless_an_unlock_is_named(self):
        self.one_near_miss()
        row = dict(address='0x100000', tries='120', arms='a,b,c', first_time='1', last_time='2', best='7', best_time='1', best_kept='kept/a.cpp',
                   best_fingerprint='now', since_progress='110', epoch_fingerprint='now', epoch_best='7', floor='2', exhausted='1', zeros='0')
        self.write('data/matching/history.tsv', '\t'.join(history.FIELDS) + '\n' + '\t'.join(row[field] for field in history.FIELDS) + '\n')
        self.assertEqual(self.queue_after(), [])
        self.assertEqual(self.queue_after(unlock='commit abc'), [0x100000])

    def test_a_measured_lever_unlocks_only_the_soft_rows_due_for_it(self):
        self.one_near_miss()
        self.write('config/matching/function_status.tsv', '\t'.join(status.FIELDS) + '\n0x100000\tnear_miss\tsoft\ttie\twhy\tproof\ta lever\t2026-11-01\t\t\n')
        self.write('config/matching/levers.tsv', '\t'.join(status.LEVER_FIELDS) + '\nfound\t2026-11-20\ttie\twhat\tproof\tyes\nbetter\t2026-11-20\ttoolchain\twhat\tproof\tyes\nunmeasured\t2026-11-21\ttie\twhat\tproof\tno\n')
        self.assertEqual(self.queue_after(), [])
        self.assertEqual(self.queue_after(unlock='lever:found'), [0x100000])
        self.assertEqual(self.queue_after(unlock='lever:better'), [])

    def test_a_function_registered_larger_than_its_chunk_is_a_merged_tail_not_a_fragment(self):
        self.write('work/matching/split/asm/functions/SCUS_973/tail.s', 'nonmatching tail, 0x534\n')
        saved = claim.SPLIT
        claim.SPLIT = os.path.join(self.directory, 'work/matching/split/asm/functions/SCUS_973')
        try:
            self.assertTrue(claim.merged_tail('tail', 1344))
            self.assertFalse(claim.merged_tail('tail', 1336))
            self.assertFalse(claim.merged_tail('missing', 1344))
        finally:
            claim.SPLIT = saved


    def wave(self, queue, claims):
        os.makedirs(os.path.join(claim.WAVES, 'T'), exist_ok=True)
        with open(claim.state_path('T'), 'w') as handle:
            json.dump({'queue': queue, 'claims': claims, 'budget': 10}, handle)

    def test_done_refuses_a_worker_that_claimed_less_than_n_while_functions_are_free(self):
        import argparse
        self.wave([1, 2, 3], {'000001': 'k01'})
        self.assertEqual(claim.done(argparse.Namespace(wave='T', worker='k01', count=3)), 1)

    def test_done_accepts_a_worker_that_claimed_n(self):
        import argparse
        self.wave([1, 2, 3], {'000001': 'k01', '000002': 'k01', '000003': 'k02'})
        self.assertEqual(claim.done(argparse.Namespace(wave='T', worker='k01', count=2)), 0)

    def test_done_accepts_a_worker_when_the_queue_is_empty(self):
        import argparse
        self.wave([1, 2], {'000001': 'k01', '000002': 'k02'})
        self.assertEqual(claim.done(argparse.Namespace(wave='T', worker='k01', count=5)), 0)

    def test_among_equal_scores_the_best_run_is_the_clean_and_latest_one(self):
        self.write('kept/first.cpp', 'int f(char *p) { return M2C_FIELD(p, int *, 4); }\n')
        self.write('kept/second.cpp', 'struct A { int x; int y; };\nint f(A *p) { return p->y; }\n')
        self.write('kept/third.cpp', 'int f(char *p) { return M2C_FIELD(p, int *, 8); }\n')
        self.write('runs.log', '1\tW1-a\t100000\t0\td1\tkept/first.cpp\tnow\n2\tW1-a\t100000\t0\td2\tkept/second.cpp\tnow\n3\tW1-a\t100000\t0\td3\tkept/third.cpp\tnow\n')
        self.assertEqual(claim.best_runs('W1')[0x100000][2], 'kept/second.cpp')

    def test_among_equal_clean_scores_the_latest_run_wins(self):
        self.write('kept/first.cpp', 'int f(int *p) { return p[1]; }\n')
        self.write('kept/second.cpp', 'int f(int *p) { return *(p + 1); }\n')
        self.write('runs.log', '1\tW1-a\t100000\t0\td1\tkept/first.cpp\tnow\n2\tW1-a\t100000\t0\td2\tkept/second.cpp\tnow\n')
        self.assertEqual(claim.best_runs('W1')[0x100000][2], 'kept/second.cpp')

    def kept(self, name, text):
        self.write(name, text)
        return name

    def test_verify_marks_a_clean_zero_as_land_a_dirty_zero_as_park_and_a_changed_score_as_a_mismatch(self):
        import io
        import contextlib
        import scorer
        self.write('data/matching/functions.tsv', 'address\tname\tsize\tstatus\tbest\ttries\tsource\tname_source\toption_name\n'
                   '0x100000\tclean\t64\ttried\t3\t1\t\t\t\n0x100100\tdirty\t64\ttried\t3\t1\t\t\t\n0x100200\tdrift\t64\ttried\t3\t1\t\t\t\n0x100300\tnear\t64\ttried\t3\t1\t\t\t\n')
        clean = self.kept('kept/a.cpp', 'struct A { int x; };\nint f(A *p) { return p->x; }\n')
        dirty = self.kept('kept/b.cpp', 'int f(char *p) { return M2C_FIELD(p, int *, 4); }\n')
        drift = self.kept('kept/c.cpp', 'int f() { return 1; }\n')
        near = self.kept('kept/d.cpp', 'int f() { return 2; }\n')
        self.write('runs.log', f'1\tW1-a\t100000\t0\td1\t{clean}\tnow\n2\tW1-a\t100100\t0\td2\t{dirty}\tnow\n'
                   f'3\tW1-a\t100200\t0\td3\t{drift}\tnow\n4\tW1-a\t100300\t4\td4\t{near}\tnow\n')
        fresh = {'return 1;': 'score 5  (x)', 'return 2;': 'score 4  (x)'}
        saved = (scorer.report, scorer.registry)
        scorer.registry = lambda: None
        scorer.report = lambda address, text, lang='c++': next((v for k, v in fresh.items() if k in text), 'score 0  (x)')
        out, err = io.StringIO(), io.StringIO()
        try:
            with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
                status = claim.verify(__import__('argparse').Namespace(wave='W1'))
        finally:
            scorer.report, scorer.registry = saved
        rows = {line.split('\t')[0]: line.split('\t')[3] for line in out.getvalue().strip().split('\n')}
        self.assertEqual((rows['0x100000'], rows['0x100200'], rows['0x100300'], status), ('LAND', 'MISMATCH logged 0, fresh 5', 'NEAR 4', 1))
        self.assertTrue(rows['0x100100'].startswith('PARK'))

    def test_land_refuses_when_logged_runs_are_ignored(self):
        import argparse
        import io
        import contextlib
        self.write('runs.log', '1\tW1-a\t100000\t0\td1\tkept/a.cpp\told\n')
        os.makedirs(os.path.join(claim.WAVES, 'W1'), exist_ok=True)
        with contextlib.redirect_stderr(io.StringIO()):
            status = claim.land(argparse.Namespace(wave='W1', reject=[], allow_ignored=False))
        self.assertEqual(status, 2)

    def test_runs_counts_the_runs_it_ignores(self):
        self.write('runs.log', '1\tW1-a\t100000\t0\tdigest\tkept/a.cpp\told\n2\tW1-a\t100000\t5\tdigest\tkept/b.cpp\tnow\n3\tW2-a\t100000\t0\td\tk\told\n')
        claim.runs('W1')
        self.assertEqual(claim.IGNORED['W1'], 1)


class RecordOnlyTests(unittest.TestCase):
    def test_only_keeps_the_sources_of_the_listed_addresses(self):
        sources = ['d/1EB960.cpp', 'd/1F78D8.cpp', 'd/202768.c', 'd/158988.cpp']
        self.assertEqual(record.only_sources(sources, ['0x1eb960', '202768']), ['d/1EB960.cpp', 'd/202768.c'])


class CompilerOverrideTests(unittest.TestCase):
    def test_ee_gcc_dir_replaces_the_compiler_for_one_run(self):
        saved = os.environ.get('EE_GCC_DIR')
        os.environ['EE_GCC_DIR'] = '/somewhere/ee-gcc2.95.3-107'
        try:
            self.assertEqual(compile_unit.compiler_directory(), '/somewhere/ee-gcc2.95.3-107')
        finally:
            if saved is None:
                del os.environ['EE_GCC_DIR']
            else:
                os.environ['EE_GCC_DIR'] = saved

    def test_without_the_variable_the_pinned_compiler_is_used(self):
        saved = os.environ.pop('EE_GCC_DIR', None)
        try:
            self.assertIn('ee-gcc2.95.3-136', compile_unit.compiler_directory())
        finally:
            if saved is not None:
                os.environ['EE_GCC_DIR'] = saved


class FingerprintTests(unittest.TestCase):
    def test_a_touched_file_with_the_same_content_keeps_its_digest(self):
        import scorer
        import tempfile
        with tempfile.NamedTemporaryFile('w', suffix='.txt', delete=False) as handle:
            handle.write('0x2396C0\n')
        before = scorer.content_digest(handle.name)
        os.utime(handle.name, (1, 1))
        self.assertEqual(scorer.content_digest(handle.name), before)
        os.remove(handle.name)

    def test_the_cache_key_depends_on_the_assembler_override(self):
        import scorer
        saved = os.environ.pop('TRY_ASSEMBLER', None)
        try:
            plain = scorer.cache_key('int f();', 'c++')
            os.environ['TRY_ASSEMBLER'] = 'sony29'
            self.assertNotEqual(scorer.cache_key('int f();', 'c++'), plain)
        finally:
            os.environ.pop('TRY_ASSEMBLER', None)
            if saved is not None:
                os.environ['TRY_ASSEMBLER'] = saved

    def test_a_changed_file_changes_its_digest(self):
        import scorer
        import tempfile
        with tempfile.NamedTemporaryFile('w', suffix='.txt', delete=False) as handle:
            handle.write('0x2396C0\n')
        before = scorer.content_digest(handle.name)
        with open(handle.name, 'a') as again:
            again.write('0x23E308\n')
        self.assertNotEqual(scorer.content_digest(handle.name), before)
        os.remove(handle.name)


class AdoptTieTests(unittest.TestCase):
    def setUp(self):
        import tempfile
        self.directory = tempfile.mkdtemp()
        self.sources = os.path.join(self.directory, 'fn')
        self.stage = os.path.join(self.directory, 'stage')
        os.makedirs(self.sources)
        os.makedirs(self.stage)
        self.saved = (adopt.SOURCES, adopt.scorer.judge)
        adopt.SOURCES = self.sources
        adopt.scorer.judge = lambda address, text, lang='c++': 0

    def tearDown(self):
        import shutil
        adopt.SOURCES, adopt.scorer.judge = self.saved
        shutil.rmtree(self.directory)

    def put(self, folder, name, text):
        with open(os.path.join(folder, name), 'w') as handle:
            handle.write(text)

    def test_a_clean_source_replaces_a_tied_one_that_breaks_a_rule(self):
        self.put(self.sources, '100000.cpp', 'int f(char *p) { return M2C_FIELD(p, int *, 4); }\n')
        self.put(self.stage, '100000.cpp', 'struct A { int x; int y; };\nint f(A *p) { return p->y; }\n')
        self.assertEqual(adopt.consider(self.stage, '100000.cpp', False), (1, 1, 1))

    def test_a_tied_source_does_not_replace_a_clean_one(self):
        self.put(self.sources, '100000.cpp', 'struct A { int x; int y; };\nint f(A *p) { return p->y; }\n')
        self.put(self.stage, '100000.cpp', 'struct B { int a; int y; };\nint f(B *p) { return p->y; }\n')
        self.assertEqual(adopt.consider(self.stage, '100000.cpp', False), (1, 0, 0))


class RepeatNoteTests(unittest.TestCase):
    def setUp(self):
        import importlib
        import tempfile
        self.module = importlib.import_module('try')
        self.directory = tempfile.mkdtemp()
        self.saved = (self.module.LAB, self.module.toolchain_fingerprint)
        self.module.LAB = self.directory
        self.source = os.path.join(self.directory, 'a.cpp')
        with open(self.source, 'w') as handle:
            handle.write('int f();\n')

    def tearDown(self):
        import shutil
        self.module.LAB, self.module.toolchain_fingerprint = self.saved
        shutil.rmtree(self.directory)

    def test_the_same_source_under_the_same_toolchain_is_a_repeat(self):
        self.module.toolchain_fingerprint = lambda: 'one'
        self.module.note_repeat(0x100000, self.source, 3)
        self.assertIn('judged 1 time', self.module.note_repeat(0x100000, self.source, 3))

    def test_the_same_source_under_another_toolchain_is_not(self):
        self.module.toolchain_fingerprint = lambda: 'one'
        self.module.note_repeat(0x100000, self.source, 3)
        self.module.toolchain_fingerprint = lambda: 'two'
        self.assertEqual(self.module.note_repeat(0x100000, self.source, 3), '')


class ScriptEntryPointTests(unittest.TestCase):
    def test_every_script_that_defines_main_calls_it(self):
        """A script that defines `main()` and never calls it exits 0 and prints nothing (record.py did, once, after an edit cut its last lines)."""
        import glob
        import re
        root = os.path.dirname(HERE)
        missing = []
        for path in sorted(glob.glob(os.path.join(HERE, '**', '*.py'), recursive=True)):
            with open(path, encoding='utf-8') as handle:
                text = handle.read()
            if re.search(r'^def main\(', text, re.M) and not re.search(r"^if __name__ == ['\"]__main__['\"]:", text, re.M):
                missing.append(os.path.relpath(path, root))
        self.assertEqual(missing, [])


class HostAliasesTests(unittest.TestCase):
    def test_a_free_function_name_is_split_into_base_and_arguments(self):
        import host_aliases
        self.assertEqual(host_aliases.split('CopyAb__FPvT0Ui'), ('CopyAb', '', 'PvT0Ui'))

    def test_a_method_name_is_split_into_base_class_and_arguments(self):
        import host_aliases
        self.assertEqual(host_aliases.split('U16Read__18CBinaryInputStream'), ('U16Read', 'CBinaryInputStream', ''))
        self.assertEqual(host_aliases.split('AddPrimPack__4GIFSiiUl'), ('AddPrimPack', 'GIFS', 'iiUl'))

    def test_a_plain_or_address_suffixed_name_is_not_a_gcc2_name(self):
        import host_aliases
        self.assertIsNone(host_aliases.split('CRef_Destruct'))
        self.assertIsNone(host_aliases.split('AddDmaCnt__4DMAS_167FC0'))

    def test_the_committed_file_is_current(self):
        import host_aliases
        self.assertEqual(host_aliases.OUTPUT.read_text(encoding='utf-8'), host_aliases.text())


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


class ParkTests(unittest.TestCase):
    def setUp(self):
        import tempfile
        self.previous = os.getcwd()
        self.directory = tempfile.mkdtemp()
        os.chdir(self.directory)
        os.makedirs('data/matching/src/fn')
        with open('data/matching/src/fn/100000.cpp', 'w') as handle:
            handle.write('int f();\n')

    def tearDown(self):
        import shutil
        os.chdir(self.previous)
        shutil.rmtree(self.directory)

    def row(self):
        return {'address': '0x100000', 'status': 'matched', 'best': '0', 'source': 'data/matching/src/fn/100000.cpp'}

    def test_an_asm_source_moves_to_the_archive_and_the_row_is_tried(self):
        row = self.row()
        destination = park.park(row, 'asm')
        self.assertEqual((row['status'], row['source'], os.path.exists(destination)), ('tried', '', True))
        self.assertTrue(destination.startswith(os.path.join('data', 'matching', 'asm-archive')))

    def test_an_unclean_source_moves_to_cleanup_pending(self):
        destination = park.park(self.row(), 'cleanup')
        self.assertTrue(destination.startswith(os.path.join('data', 'matching', 'cleanup-pending')))

    def test_a_regression_keeps_its_source_and_takes_the_new_score(self):
        row = self.row()
        self.assertEqual(park.park(row, 'regression', 3), '')
        self.assertEqual((row['status'], row['best'], os.path.exists('data/matching/src/fn/100000.cpp')), ('tried', '3', True))


class FunctionFlagsTests(unittest.TestCase):
    def test_a_listed_function_gets_its_flags_and_others_none(self):
        with tempfile.TemporaryDirectory() as directory:
            os.makedirs(os.path.join(directory, 'config', 'us'))
            with open(os.path.join(directory, 'config', 'us', 'function_flags.tsv'), 'w') as handle:
                handle.write('address\tflags\tnote\n0x1C9058\t-fno-schedule-insns -fno-gcse\t6 to 3\n')
            saved = compile_unit.ROOT
            compile_unit.ROOT = directory
            compile_unit.function_flags.cache_clear()
            try:
                self.assertEqual(compile_unit.flags_for(0x1C9058), ['-fno-schedule-insns', '-fno-gcse'])
                self.assertEqual(compile_unit.flags_for(0x1C905C), [])
            finally:
                compile_unit.ROOT = saved
                compile_unit.function_flags.cache_clear()


class WriteTreeTests(unittest.TestCase):
    def test_unchanged_files_keep_their_time_and_stale_files_go(self):
        import export_src
        with tempfile.TemporaryDirectory() as directory:
            root = os.path.join(directory, 'src')
            export_src.write_tree(root, {'a/one.cpp': b'1', 'two.cpp': b'2'})
            kept = os.path.join(root, 'a', 'one.cpp')
            os.utime(kept, ns=(1_000_000_000, 1_000_000_000))
            removed = export_src.write_tree(root, {'a/one.cpp': b'1', 'three.cpp': b'3'})
            self.assertEqual(os.stat(kept).st_mtime_ns, 1_000_000_000)
            self.assertFalse(os.path.exists(os.path.join(root, 'two.cpp')))
            self.assertEqual(removed, 1)
            self.assertEqual(open(os.path.join(root, 'three.cpp'), 'rb').read(), b'3')

    def test_a_changed_file_is_rewritten(self):
        import export_src
        with tempfile.TemporaryDirectory() as directory:
            root = os.path.join(directory, 'src')
            export_src.write_tree(root, {'one.cpp': b'old'})
            os.utime(os.path.join(root, 'one.cpp'), ns=(1_000_000_000, 1_000_000_000))
            export_src.write_tree(root, {'one.cpp': b'new'})
            self.assertEqual(open(os.path.join(root, 'one.cpp'), 'rb').read(), b'new')
            self.assertNotEqual(os.stat(os.path.join(root, 'one.cpp')).st_mtime_ns, 1_000_000_000)


class ElfminiTests(unittest.TestCase):
    @staticmethod
    def object_bytes():
        """A relocatable object with a .text of 8 bytes, a function `func` in it, an undefined `ext` and one R_MIPS_26 relocation against `ext`."""
        text, strings = b'\x00' * 8, b'\0func\0ext\0'
        symbols = struct.pack('<IIIBBH', 0, 0, 0, 0, 0, 0) + struct.pack('<IIIBBH', 1, 0, 8, 0x12, 0, 1) + struct.pack('<IIIBBH', 6, 0, 0, 0x10, 0, 0)
        relocations = struct.pack('<II', 4, (2 << 8) | 4)
        names = b'\0.text\0.symtab\0.strtab\0.rel.text\0.shstrtab\0'
        bodies = [(b'', 0), (text, 1), (symbols, 2), (strings, 3), (relocations, 9), (names, 3)]
        offset, headers, blob = 52, [struct.pack('<10I', *([0] * 10))], b''
        titles = ['.text', '.symtab', '.strtab', '.rel.text', '.shstrtab']
        for index, (body, kind) in enumerate(bodies[1:]):
            link = 3 if titles[index] == '.symtab' else 2 if titles[index] == '.rel.text' else 0
            headers.append(struct.pack('<10I', names.index(titles[index].encode()), kind, 0, 0, offset + len(blob), len(body), link, 0, 4, 0))
            blob += body
        section_offset = offset + len(blob)
        header = b'\x7fELF\x01\x01\x01' + b'\0' * 9 + struct.pack('<HHIIIIIHHHHHH', 1, 8, 1, 0, 0, section_offset, 0, 52, 0, 0, 40, len(headers), len(headers) - 1)
        return header + blob + b''.join(headers)

    def test_sections_symbols_and_relocations(self):
        import elfmini
        elf = elfmini.Elf(self.object_bytes())
        self.assertEqual(elf.section('.text')['size'], 8)
        self.assertEqual(elf.symbols()[1], ('func', 0, 8, 0x12, elf.section_index('.text')))
        self.assertEqual((elf.symbols()[2][0], elf.symbols()[2][4]), ('ext', elfmini.SHN_UNDEF))
        self.assertEqual(elf.relocations('.rel.text'), [(4, 4, 2)])
        self.assertEqual(elf.relocations('.rel.data'), [])

    def test_a_big_endian_or_wrong_file_is_refused(self):
        import elfmini
        with self.assertRaises(ValueError):
            elfmini.Elf(b'\x7fELF\x01\x02' + b'\0' * 60)


class PortingDataTests(unittest.TestCase):
    def test_the_call_graph_table_has_one_row_per_caller_and_a_header(self):
        text = call_graph.render([(0x100, 'A', 0x200, 'B', 'call', 2), (0x100, 'A', 0x300, 'C', 'tail', 1), (0x100, 'A', -1, 'memset', 'call', 1),
                                  (0x100, 'A', -1, '-', 'indirect', 3)])
        self.assertEqual(text.splitlines()[0], 'caller_address\tcaller\tcallees\tindirect')
        self.assertEqual(text.splitlines()[1], '0X100\tA\t200x2 t300 memset\t3')
        self.assertEqual(len(text.splitlines()), 2)

    def test_the_sdk_range_is_platform_and_a_sly2_only_run_takes_the_layer_before_it(self):
        categories = {'layers': {'platform_files': ['gs'], 'layer_modules': {'x+y': 'game'}, 'game_subsystems': ['player']}, 'modules': {}, 'files': {'jt': 'player', 'dl': 'core'}}
        self.assertEqual([layers.layer_of_module(module, categories) for module in ('sdk', 'gs', 'jt', 'dl', 'x+y', 'new_1234')], ['platform', 'platform', 'game', 'engine', 'game', None])

    def test_murray_is_game_and_a_new_run_behind_a_platform_run_is_engine(self):
        layer_of = layers.layer_function()
        self.assertEqual((layer_of(0x1B4438), layer_of(0x1C9940)), ('game', 'engine'))

    def test_pointer_tables_find_plain_arrays_and_vtable_slot_pairs(self):
        starts = {0x100, 0x200, 0x300}
        words = (0x100, 0x200, 7, 0, 0x300, 0, 0x100, 0x400)
        self.assertEqual(pointer_tables.find_runs(0, words, starts, 4, 0), [(0, 4, [0x100, 0x200])])
        self.assertEqual(pointer_tables.find_runs(0, words[2:], starts, 8, 0), [(8, 8, [0x300, 0x100])])

    def test_a_host_error_is_reduced_to_its_kind_for_the_counts(self):
        self.assertEqual(check_host_syntax.kind("cast from pointer to smaller type 'int' loses information"), "cast from pointer to smaller type 'X' loses information")

    def test_the_c_view_headers_are_not_counted_as_host_failures(self):
        self.assertIn('soview.h', check_host_syntax.HEADERS_NOT_HOST)

    def test_the_inline_helper_headers_compile_on_a_host(self):
        for name in ('ps2inline.h', 'vu0inline.h', 'vu0class.h'):
            self.assertNotIn(name, check_host_syntax.HEADERS_NOT_HOST)

    def test_every_c_view_header_says_it_is_c_only(self):
        for name in os.listdir(os.path.join(check_host_syntax.ROOT, 'include')):
            if name.endswith('view.h'):
                self.assertIn(name, check_host_syntax.HEADERS_NOT_HOST)


class BlockerTests(unittest.TestCase):
    @staticmethod
    def lines(instructions):
        return [f'    /* 0 0 0 */  {instruction}' for instruction in instructions]

    def framed_function(self, special, plain):
        return self.lines(['addiu      $sp, $sp, -0x20'] + special + ['lw         $v0, 0x0($a0)'] * plain + ['jr         $ra', 'addiu      $sp, $sp, 0x20'])

    def test_a_framed_function_with_few_special_instructions_is_inline(self):
        lines = self.framed_function(['pextuw     $v1, $zero, $v0'], 40)
        self.assertTrue(classify_blockers.is_inline(lines, classify_blockers.mnemonics_of(lines)))

    def test_a_frameless_function_with_one_sync_is_inline(self):
        lines = self.lines(['lw         $v0, 0x0($a0)'] * 40 + ['sync', 'jr         $ra', 'addiu      $v0, $zero, 6'])
        self.assertTrue(classify_blockers.is_inline(lines, classify_blockers.mnemonics_of(lines)))

    def test_a_marker_only_handwritten_line_is_listed_as_marker_only(self):
        import tempfile
        with tempfile.TemporaryDirectory() as directory:
            path = os.path.join(directory, 'handwritten_asm.txt')
            with open(path, 'w') as handle:
                handle.write('# comment\n0x235110 func_00235110 104 marker\n0x14CFE0 StaticInitClock 136 at\n0x234700 AddIntcHandler 16 marker,syscall\n')
            saved = classify_blockers.HANDWRITTEN
            classify_blockers.HANDWRITTEN = path
            try:
                self.assertEqual(classify_blockers.marker_only(), {0x235110})
            finally:
                classify_blockers.HANDWRITTEN = saved

    def test_a_function_that_swaps_gp_around_a_call_is_inline(self):
        lines = self.framed_function(['daddu      $s0, $gp, $zero', 'daddu      $gp, $v1, $zero', 'jalr       $a2', 'daddu      $gp, $s0, $zero'], 20)
        self.assertTrue(classify_blockers.uses_global_pointer(lines))
        self.assertEqual(classify_blockers.kind_of(classify_blockers.mnemonics_of(lines)), None)

    def test_a_vsqrt_word_is_read_as_vsqrt_and_a_sqrt_helper_function_is_helper_covered(self):
        lines = self.framed_function(['vmul.xyz   $vf1, $vf2, $vf2', 'vaddw.x    $vf2, $vf0, $vf0w', 'vadday.x   $vf2, $vf1, $vf1', 'vmaddz.x   $vf1, $vf2, $vf1',
                                      '.word      0x4A0103BD                    # vsqrt      $Q, $vf1x # 00000000 <InstrIdType: CPU_COP2>', 'vwaitq',
                                      'vaddq.x    $vf1, $vf0, $Q'], 60)
        mnemonics = classify_blockers.mnemonics_of(lines)
        self.assertIn('vsqrt', mnemonics)
        self.assertTrue(classify_blockers.helper_covered(mnemonics))

    def test_a_syscall_stub_stays_a_blocker(self):
        lines = self.lines(['addiu      $v1, $zero, 0x3C', 'syscall', 'jr         $ra', 'nop'])
        self.assertFalse(classify_blockers.is_inline(lines, classify_blockers.mnemonics_of(lines)))

    def test_a_framed_function_over_the_cutoff_stays_a_blocker(self):
        lines = self.framed_function(['vftoi4.xyzw $vf1, $vf2'] * 5, 20)
        self.assertFalse(classify_blockers.is_inline(lines, classify_blockers.mnemonics_of(lines)))

    def test_a_framed_function_that_builds_vu_vector_temporaries_is_inline_over_the_cutoff(self):
        lines = self.framed_function(['vadd.xyzw  $vf1, $vf2, $vf3'] * 5 + ['jal        func_002564B8'], 20)
        self.assertTrue(classify_blockers.is_inline(lines, classify_blockers.mnemonics_of(lines)))

    def test_a_frameless_function_that_builds_vu_vector_temporaries_stays_a_blocker(self):
        lines = self.lines(['vadd.xyzw  $vf1, $vf2, $vf3', 'jal        func_002564B8', 'jr         $ra', 'nop'])
        self.assertFalse(classify_blockers.is_inline(lines, classify_blockers.mnemonics_of(lines)))

    def test_a_small_framed_function_whose_vu_arithmetic_a_helper_emits_is_inline_over_the_cutoff(self):
        lines = self.framed_function(['lqc2       $vf1, 0x0($a0)', 'vsub.xyzw  $vf1, $vf2, $vf1', 'sqc2       $vf1, 0x0($a1)'] * 6, 4)
        self.assertGreater(classify_blockers.special_share(classify_blockers.mnemonics_of(lines)), classify_blockers.INLINE_SHARE)
        self.assertTrue(classify_blockers.is_inline(lines, classify_blockers.mnemonics_of(lines)))

    def test_a_vu_instruction_no_helper_emits_keeps_the_function_a_blocker(self):
        lines = self.framed_function(['vftoi4.xyzw $vf1, $vf2'] * 6, 4)
        self.assertFalse(classify_blockers.helper_covered(classify_blockers.mnemonics_of(lines)))
        self.assertFalse(classify_blockers.is_inline(lines, classify_blockers.mnemonics_of(lines)))

    def test_a_helper_covered_function_over_the_size_cap_stays_a_blocker(self):
        lines = self.framed_function(['vsub.xyzw  $vf1, $vf2, $vf1'] * 30, classify_blockers.HELPER_COVERED_MAX_INSTRUCTIONS)
        self.assertFalse(classify_blockers.is_inline(lines, classify_blockers.mnemonics_of(lines)))

    def test_a_covered_vu_function_with_an_mmi_instruction_stays_a_blocker(self):
        lines = self.framed_function(['vsub.xyzw  $vf1, $vf2, $vf1'] * 6 + ['pextuw     $v1, $zero, $v0'], 4)
        self.assertFalse(classify_blockers.is_inline(lines, classify_blockers.mnemonics_of(lines)))

    def test_a_frameless_function_stays_a_blocker(self):
        lines = self.lines(['pextuw     $v1, $zero, $v0'] + ['lw         $v0, 0x0($a0)'] * 40 + ['jr         $ra', 'nop'])
        self.assertFalse(classify_blockers.is_inline(lines, classify_blockers.mnemonics_of(lines)))

    def test_a_source_that_includes_the_vu0_helpers_is_compiled_with_the_vu0_flag(self):
        import compile_unit
        self.assertTrue(compile_unit.includes_vu0_helpers('#include "types.h"\n#include "vu0inline.h"\n'))
        self.assertFalse(compile_unit.includes_vu0_helpers('#include "types.h"\n#include "ps2inline.h"\n'))
        self.assertTrue(compile_unit.includes_vu0_helpers('#include "types.h"\n#include "vu0class.h"\n'))

    def test_guard_flags_a_matched_function_with_a_listed_instruction_and_no_helper_header(self):
        functions = [('Plain', 'a.cpp', ['lw', 'pextuw'], '#include "types.h"')]
        self.assertEqual(classify_blockers.unhelped_specials(functions), [('Plain', 'a.cpp', 'mmi')])

    def test_guard_passes_a_helper_user_and_instructions_the_compiler_emits(self):
        functions = [('Helped', 'b.cpp', ['lw', 'lqc2'], '#include "vu0inline.h"'),
                     ('Compiled', 'c.cpp', ['por', 'mult1', 'max.s', 'min.s'], '')]
        self.assertEqual(classify_blockers.unhelped_specials(functions), [])

    def test_vu_instructions_are_a_blocker(self):
        self.assertEqual(classify_blockers.kind_of(['lw', 'lqc2', 'jr']), 'vu')
        self.assertEqual(classify_blockers.kind_of(['vmulax.xyz', 'jr']), 'vu')

    def test_mmi_and_system_instructions(self):
        self.assertEqual(classify_blockers.kind_of(['pextuw', 'jr']), 'mmi')
        self.assertEqual(classify_blockers.kind_of(['mfc0', 'jr']), 'system')

    def test_plain_code_and_division_checks_are_not_blockers(self):
        self.assertIsNone(classify_blockers.kind_of(['addiu', 'div', 'break', 'mflo', 'jr']))

    def test_an_epilogue_left_behind_does_not_transfer_control(self):
        self.assertFalse(classify_blockers.transfers_control(['addiu', 'nop']))

    def test_a_function_that_returns_transfers_control(self):
        self.assertTrue(classify_blockers.transfers_control(['addiu', 'jr', 'nop']))

    def test_a_branch_transfers_control(self):
        self.assertTrue(classify_blockers.transfers_control(['bc1t', 'nop']))

    def test_a_call_target_is_a_reference(self):
        jal = (3 << 26) | (0x00100040 >> 2)
        self.assertIn(0x00100040, classify_blockers.references_in_words([jal], 0x00100000))

    def test_a_branch_target_is_a_reference(self):
        beq_forward_two = (4 << 26) | 2  # beq $zero, $zero, +2 at 0x100000: target 0x10000C
        self.assertIn(0x0010000C, classify_blockers.references_in_words([beq_forward_two], 0x00100000))

    def test_a_lui_addiu_pair_is_a_reference(self):
        lui = (15 << 26) | (2 << 16) | 0x0011  # lui $v0, 0x11
        addiu = (9 << 26) | (2 << 21) | (2 << 16) | 0x8000  # addiu $v0, $v0, -0x8000
        self.assertIn(0x00108000, classify_blockers.references_in_words([lui, addiu], 0x00100000))

    def test_a_pointer_in_data_is_a_reference(self):
        self.assertIn(0x00123450, classify_blockers.references_in_words([0x00123450], 0x002A0000))

    def test_an_address_nothing_aims_at_is_not_a_reference(self):
        self.assertNotIn(0x00100100, classify_blockers.references_in_words([0x00000000, (3 << 26) | (0x00100040 >> 2)], 0x00100000))

    def test_mnemonics_are_read_from_splat_lines(self):
        lines = ['    /* 0 00100000 0C000000 */  jal        Callee\n', '    /* 4 00100004 2A00023C */  lqc2       $vf1, 0($a0)\n']
        self.assertEqual(classify_blockers.mnemonics_of(lines), ['jal', 'lqc2'])

    REPORT = {'measures': {}, 'categories': [{'id': 'game', 'name': 'Game', 'measures': {}}], 'units': [
        {'name': 'a', 'metadata': {'progress_categories': ['game']}, 'sections': [], 'functions': [
            {'name': 'f', 'size': '100', 'fuzzy_match_percent': 100.0}, {'name': 'g', 'size': '300'}, {'name': 'h', 'size': '100', 'fuzzy_match_percent': 40.0}]}]}

    def test_a_final_blocker_leaves_the_count(self):
        import copy
        report = copy.deepcopy(self.REPORT)
        left = blockers_report.apply(report, {'g': 'system'})
        self.assertEqual(left, {'functions': 1, 'bytes': 300, 'kinds': {'system': 1}})
        self.assertEqual((report['measures']['total_code'], report['measures']['matched_code']), ('200', '100'))
        self.assertEqual((report['measures']['total_functions'], report['measures']['matched_functions']), (2, 1))
        self.assertEqual(report['categories'][0]['measures']['total_code'], '200')

    def test_a_blocker_left_in_the_report_stays_unmatched(self):
        import copy
        report = copy.deepcopy(self.REPORT)
        self.assertEqual(blockers_report.apply(report, {})['functions'], 0)
        self.assertEqual((report['measures']['total_code'], report['measures']['matched_code']), ('500', '100'))

    def test_a_unit_of_only_final_blockers_is_complete(self):
        import copy
        report = copy.deepcopy(self.REPORT)
        blockers_report.apply(report, {'f': 'vu', 'g': 'vu', 'h': 'vu'})
        self.assertTrue(report['units'][0]['metadata']['complete'])
        self.assertNotIn('excluded_functions', report['units'][0]['metadata'])

    def test_recompute_without_blockers_keeps_the_totals(self):
        import copy
        report = copy.deepcopy(self.REPORT)
        blockers_report.recompute(report)
        self.assertEqual((report['measures']['total_code'], report['measures']['matched_code']), ('500', '100'))


class ProgressTests(unittest.TestCase):
    def capture(self, enabled, ticks):
        import io
        old = os.environ.get('PROGRESS')
        if enabled:
            os.environ['PROGRESS'] = '1'
        else:
            os.environ.pop('PROGRESS', None)
        try:
            stream = io.StringIO()
            tracker = progress.Progress(ticks, 'test', interval=0, stream=stream)
            for index in range(ticks):
                tracker.tick(f'item {index}')
            tracker.done('ok')
            return stream.getvalue(), tracker
        finally:
            if old is None:
                os.environ.pop('PROGRESS', None)
            else:
                os.environ['PROGRESS'] = old

    def test_nothing_is_printed_unless_progress_is_set(self):
        text, tracker = self.capture(False, 3)
        self.assertEqual(text, '')
        self.assertEqual(tracker.suffix(), '')

    def test_a_line_per_item_with_the_count_and_the_percentage(self):
        text, _ = self.capture(True, 4)
        lines = text.strip().split('\n')
        self.assertTrue(lines[0].startswith('[test] 1/4 25%'))
        self.assertTrue(lines[3].startswith('[test] 4/4 100%'))
        self.assertTrue(lines[-1].startswith('[test] done in'))

    def test_the_heartbeat_names_what_is_running_while_nothing_finishes(self):
        import io
        import time
        old = os.environ.get('PROGRESS')
        os.environ['PROGRESS'] = '1'
        try:
            stream = io.StringIO()
            tracker = progress.Progress(5, 'beat', interval=100, heartbeat=0.05, stream=stream)
            tracker.begin('1FC270')
            time.sleep(0.3)
            tracker.done()
            self.assertIn('running 1FC270', stream.getvalue())
            self.assertIn('0/5', stream.getvalue())
        finally:
            if old is None:
                os.environ.pop('PROGRESS', None)
            else:
                os.environ['PROGRESS'] = old

    def test_items_finishing_out_of_order_leave_the_others_running(self):
        import io
        old = os.environ.get('PROGRESS')
        os.environ['PROGRESS'] = '1'
        try:
            stream = io.StringIO()
            tracker = progress.Progress(3, 'order', interval=0, heartbeat=0, stream=stream)
            tracker.begin('A')
            tracker.begin('B')
            tracker.tick('6 -> 5', 'B')
            self.assertIn('1/3', stream.getvalue())
            self.assertIn('running A', stream.getvalue())
            self.assertNotIn('running A, B', stream.getvalue())
            self.assertIn('last 6 -> 5', stream.getvalue())
        finally:
            if old is None:
                os.environ.pop('PROGRESS', None)
            else:
                os.environ['PROGRESS'] = old

    def test_clock_formats_seconds_minutes_and_hours(self):
        self.assertEqual(progress.clock(42), '42s')
        self.assertEqual(progress.clock(125), '2m05s')
        self.assertEqual(progress.clock(3725), '1h02m')


class PairVersionsTests(unittest.TestCase):
    def test_a_jal_target_is_dropped(self):
        self.assertEqual(pair_versions.normalise(0x0C000100), pair_versions.normalise(0x0C0FFFFF))

    def test_an_address_immediate_is_dropped_but_the_registers_are_kept(self):
        lui_a = 0x3C040020  # lui $a0, 0x20
        lui_b = 0x3C040021
        lui_other_register = 0x3C050020
        self.assertEqual(pair_versions.normalise(lui_a), pair_versions.normalise(lui_b))
        self.assertNotEqual(pair_versions.normalise(lui_a), pair_versions.normalise(lui_other_register))

    def test_an_instruction_without_an_address_part_is_kept(self):
        self.assertNotEqual(pair_versions.normalise(0x00851021), pair_versions.normalise(0x00851022))  # addu: the function field matters


class DiscExtractTests(unittest.TestCase):
    def record(self, name, lba, size, is_directory=False):
        identifier = name.encode()
        length = 33 + len(identifier) + (1 - len(identifier) % 2)
        data = bytearray(length)
        data[0] = length
        struct.pack_into('<I', data, 2, lba)
        struct.pack_into('<I', data, 10, size)
        data[25] = 2 if is_directory else 0
        data[32] = len(identifier)
        data[33:33 + len(identifier)] = identifier
        return bytes(data)

    def test_directory_reads_names_extents_and_sizes(self):
        import io
        content = self.record('\x00', 20, 2048, True) + self.record('\x01', 20, 2048, True) + self.record('SYSTEM.CNF;1', 30, 50) + self.record('SUB', 40, 2048, True)
        sector = content + bytes(2048 - len(content))
        handle = io.BytesIO(bytes(2048 * 20) + sector)
        entries = disc_extract.directory(handle, 20, 2048)
        self.assertEqual(entries, [('SYSTEM.CNF', 30, 50, False), ('SUB', 40, 2048, True)])


class VersionCheckTests(unittest.TestCase):
    def test_a_lui_with_an_addiu_sign_extends_the_low_half(self):
        self.assertEqual(version_check.address_of(0x3C020029, 0x24428000), 0x288000)

    def test_a_lui_with_an_ori_zero_extends_the_low_half(self):
        self.assertEqual(version_check.address_of(0x3C020029, 0x3442F000), 0x29F000)

    def test_a_small_positive_low_half(self):
        self.assertEqual(version_check.address_of(0x3C02002B, 0x8C430010), 0x2B0010)


class PalReportTests(unittest.TestCase):
    def report(self):
        return {'version': 2, 'categories': [{'id': 'game', 'name': 'Game code'}], 'units': [
            {'name': 'one', 'functions': [{'name': 'A', 'size': '100', 'fuzzy_match_percent': 100.0}, {'name': 'B', 'size': '300', 'fuzzy_match_percent': 40.0}],
             'metadata': {'progress_categories': ['game']}},
            {'name': 'two', 'functions': [{'name': 'C', 'size': '200', 'fuzzy_match_percent': 100.0}], 'metadata': {'progress_categories': ['game']}},
            {'name': 'data/rodata', 'functions': [], 'metadata': {'progress_categories': ['data']}},
            {'name': 'data/rodata-c', 'functions': [], 'metadata': {'progress_categories': ['data']}}]}

    def test_only_a_function_checked_for_the_other_version_counts_as_matched(self):
        built = pal_report.build(self.report(), {'A': True, 'B': False, 'C': False}, {'.rodata': 5000, '.data': 0, '.vutext': 0, '.irx': 0})
        shown = built['measures']
        self.assertEqual((shown['total_code'], shown['matched_code'], shown['matched_functions'], shown['total_functions']), ('600', '100', 1, 3))

    def test_a_unit_is_complete_when_all_its_functions_are_matched(self):
        built = pal_report.build(self.report(), {'A': True, 'B': True, 'C': False}, {'.rodata': 5000, '.data': 0, '.vutext': 0, '.irx': 0})
        complete = {unit['name']: unit['metadata']['complete'] for unit in built['units']}
        self.assertTrue(complete['one'])
        self.assertFalse(complete['two'])

    def test_a_function_renamed_in_the_registry_keeps_its_pal_status_through_the_committed_bridge(self):
        import tempfile
        with tempfile.TemporaryDirectory() as folder:
            os.makedirs(os.path.join(folder, 'config', 'eu'))
            with open(os.path.join(folder, 'config', 'eu', 'us_names.tsv'), 'w') as handle:
                handle.write('us_address\tus_name\n0x100000\tA\n')
            status_path = os.path.join(folder, 'c_status.tsv')
            with open(status_path, 'w') as handle:
                handle.write('us_address\tname\tother_address\tpair\tscore\taddresses\n0x100000\tRenamed__4CRef\t0X100000\tsame\t0\tok\n')
            old = pal_report.LAB
            pal_report.LAB = folder
            try:
                status, _ = pal_report.read_status(status_path)
            finally:
                pal_report.LAB = old
        self.assertTrue(status['A'])

    def test_the_bridge_keeps_only_the_functions_whose_us_name_differs(self):
        import tempfile
        with tempfile.TemporaryDirectory() as folder:
            status_path = os.path.join(folder, 'c_status.tsv')
            with open(status_path, 'w') as handle:
                handle.write('us_address\tname\tother_address\tpair\tscore\taddresses\n'
                             '0x100000\tRenamed\t0X100000\tsame\t0\tok\n0x100100\tSame\t0X100100\tsame\t0\tok\n')
            bridge = pal_report.make_bridge(status_path, {0x100000: 'Old', 0x100100: 'Same'})
        self.assertEqual(bridge, {0x100000: 'Old'})

    def test_check_finds_a_matched_function_without_a_pal_row_and_a_stale_row(self):
        import argparse
        import json
        import tempfile
        with tempfile.TemporaryDirectory() as folder:
            os.makedirs(os.path.join(folder, 'src'))
            with open(os.path.join(folder, 'src', 'MANIFEST.tsv'), 'w') as handle:
                handle.write('address\tname\tsize\tfile\n0X100000\tA\t100\tx/A.cpp\n0X100100\tB\t100\tx/B.cpp\n')
            status = os.path.join(folder, 'c_status.tsv')
            with open(status, 'w') as handle:
                handle.write('us_address\tname\tother_address\tpair\tscore\taddresses\n0X100000\tA\t0X100000\tsame\t0\tok\n0X100200\tC\t0X100200\tsame\t0\tok\n')
            us_report = os.path.join(folder, 'us.json')
            json.dump(self.report(), open(us_report, 'w'))
            old = pal_report.LAB
            pal_report.LAB = folder
            try:
                missing = pal_report.check(argparse.Namespace(status=status, us_report=us_report, out=os.path.join(folder, 'eu.json')))
            finally:
                pal_report.LAB = old
        text = '\n'.join(missing)
        self.assertIn('B (0X100100) is matched but has no row', text.replace('0x', '0X'))
        self.assertIn('0X100200', text.replace('0x', '0X'))
        self.assertIn('eu.json is missing', text)

    def test_check_accepts_a_report_that_is_what_the_us_report_and_the_status_give(self):
        import argparse
        import json
        import tempfile
        with tempfile.TemporaryDirectory() as folder:
            os.makedirs(os.path.join(folder, 'src'))
            with open(os.path.join(folder, 'src', 'MANIFEST.tsv'), 'w') as handle:
                handle.write('address\tname\tsize\tfile\n0X100000\tA\t100\tx/A.cpp\n')
            status = os.path.join(folder, 'c_status.tsv')
            with open(status, 'w') as handle:
                handle.write('us_address\tname\tother_address\tpair\tscore\taddresses\n0X100000\tA\t0X100000\tsame\t0\tok\n')
            us_report, out = os.path.join(folder, 'us.json'), os.path.join(folder, 'eu.json')
            json.dump(self.report(), open(us_report, 'w'))
            json.dump(pal_report.build(self.report(), {'A': True}, {'.rodata': 5000, '.data': 0, '.vutext': 0, '.irx': 0}), open(out, 'w'))
            old = pal_report.LAB
            pal_report.LAB = folder
            try:
                self.assertEqual(pal_report.check(argparse.Namespace(status=status, us_report=us_report, out=out)), [])
                json.dump(pal_report.build(self.report(), {'A': False}, {'.rodata': 5000, '.data': 0, '.vutext': 0, '.irx': 0}), open(out, 'w'))
                stale = pal_report.check(argparse.Namespace(status=status, us_report=us_report, out=out))
            finally:
                pal_report.LAB = old
        self.assertEqual(len(stale), 1)
        self.assertIn('run `make pal`', stale[0])

    def test_the_data_unit_has_the_other_versions_size_and_the_owned_rodata_unit_is_left_out(self):
        built = pal_report.build(self.report(), {}, {'.rodata': 5000, '.data': 0, '.vutext': 0, '.irx': 0})
        names = [unit['name'] for unit in built['units']]
        self.assertIn('data/rodata', names)
        self.assertNotIn('data/rodata-c', names)
        self.assertEqual(built['measures']['total_data'], '5000')
        self.assertNotIn('matched_data', built['measures'])


class MutateM2cTests(unittest.TestCase):
    def rng(self):
        return mutate.random.Random(3)

    def test_leading_argument_declares_and_passes_arg0(self):
        lines = ['M2C_UNK Callee(s32);', 'void F(s8 *arg0) {', '    Callee(1);', '}']
        changed = mutate.leading_argument(lines, 2, self.rng())
        self.assertEqual(changed[0], 'M2C_UNK Callee(s8 *, s32);')
        self.assertEqual(changed[2], '    Callee(arg0, 1);')

    def test_leading_argument_needs_arg0(self):
        self.assertIsNone(mutate.leading_argument(['M2C_UNK Callee(s32);', 'void F(s8 *p) {', '    Callee(1);', '}'], 2, self.rng()))

    def test_return_kind_only_voids_a_discarded_result(self):
        lines = ['s32 Callee(s32);', 'void F(void) {', '    x = Callee(1);', '}']
        self.assertIsNone(mutate.callee_return_kind(lines, 2, self.rng()))
        lines[2] = '    Callee(1);'
        self.assertEqual(mutate.callee_return_kind(lines, 2, self.rng())[0], 'void Callee(s32);')

    def test_float_parameter_toggles_one_parameter(self):
        changed = mutate.float_parameter(['M2C_UNK SetRate(s8 *, M2C_UNK);', 'void F(void) {', '    SetRate(p, 1);', '}'], 2, self.rng())
        self.assertEqual(changed[0], 'M2C_UNK SetRate(s8 *, f32);')

    def test_pointer_stride_scales_back(self):
        lines = ['void F(void) {', '    s32 *cursor;', '    cursor += 4;', '}']
        changed = mutate.pointer_stride(lines, 2, mutate.random.Random(0))
        self.assertIn(changed[2], ('    cursor += 1;', '    cursor += 4;'))

    def test_bit_test_cast_adds_and_removes_the_int_cast(self):
        added = mutate.bit_test_cast(['    if ((x >> 0x3C) & 1) {'], 0, self.rng())
        self.assertIn('>> 0x3C) & 1', added[0])
        self.assertTrue('(int)' in added[0] or '(u32)' in added[0])
        removed = mutate.bit_test_cast(['    if ((int)(x >> 0x3C) & 1) {'], 0, self.rng())
        self.assertNotIn('(int)', removed[0])

    def test_long_shift_marks_the_constant_long(self):
        self.assertEqual(mutate.long_shift(['    f |= 0x8000 << 0x23;'], 0, self.rng())[0], '    f |= 0x8000L << 0x23;')

    def test_volatile_reads_are_not_a_mutation(self):
        self.assertNotIn(mutate.volatile_slot, mutate.MUTATIONS)


class ListingTests(unittest.TestCase):
    FUNCTIONS = [
        {'address': '0X100010', 'name': 'b', 'size': 40, 'module': 'm', 'status': 'asm', 'named': True},
        {'address': '0X100000', 'name': 'a', 'size': 8, 'module': 'm', 'status': 'c', 'named': False},
        {'address': '0X100020', 'name': 'c', 'size': 16, 'module': 'n', 'status': 'asm', 'named': False},
    ]

    def test_filters_by_module_and_status(self):
        self.assertEqual([f['name'] for f in list_functions.select(self.FUNCTIONS, module='m', status='asm')], ['b'])

    def test_sorts_smallest_first(self):
        self.assertEqual([f['name'] for f in list_functions.select(self.FUNCTIONS, order='size')], ['a', 'c', 'b'])

    def test_unnamed_only(self):
        self.assertEqual([f['name'] for f in list_functions.select(self.FUNCTIONS, unnamed=True)], ['a', 'c'])

    def test_unit_selector(self):
        entry = ['0X1002A8', 'Foo', '168', 'mat/Foo.cpp']
        self.assertTrue(all(check_unit.matches(entry, selector) for selector in (None, 'mat', '0X1002A8', 'Foo', 'src/mat/Foo.cpp')))
        self.assertFalse(check_unit.matches(entry, 'other'))


SAMPLE_SOURCE = '''extern "C" void func_00100010(int);
extern "C" int func_00100020(int);
void f(int *p)
{
    func_00100010(1);
    while (*p != 0) {
        *p = func_00100020(*p);
    }
    func_00100010(2);
}
'''.split('\n')


class MutationTests(unittest.TestCase):
    def results(self, mutation):
        rng = mutate.random.Random(1)
        found = set()
        for _ in range(50):
            for index in range(len(SAMPLE_SOURCE)):
                changed = mutation(SAMPLE_SOURCE, index, rng)
                if changed and changed != SAMPLE_SOURCE:
                    found.add('\n'.join(changed))
        return found

    def test_callee_returning_nothing_can_return_int(self):
        self.assertTrue(any('extern "C" int func_00100010(int);' in text for text in self.results(mutate.flip_callee_return)))

    def test_callee_used_in_an_expression_stays_int(self):
        self.assertFalse(any('extern "C" void func_00100020' in text for text in self.results(mutate.flip_callee_return)))

    def test_while_becomes_a_bottom_tested_goto_loop(self):
        self.assertTrue(any('goto test_5;' in text and 'if (*p != 0) goto loop_5;' in text for text in self.results(mutate.while_to_goto)))

    def test_while_with_break_is_left_alone(self):
        lines = ['void g(int *p)', '{', '    while (*p) {', '        if (*p == 3) break;', '    }', '}']
        self.assertIsNone(mutate.while_to_goto(lines, 2, mutate.random.Random(1)))

    def test_while_becomes_a_guarded_do_while(self):
        lines = ['void g(int *p)', '{', '    while (*p > 0) {', '        *p = *p - 1;', '    }', '}']
        text = '\n'.join(mutate.while_to_dowhile(lines, 2, mutate.random.Random(1)))
        self.assertIn('if (*p > 0) {', text)
        self.assertIn('} while (*p > 0);', text)

    def test_while_with_continue_is_not_rotated(self):
        lines = ['void g(int *p)', '{', '    while (*p) {', '        if (*p == 3) continue;', '    }', '}']
        self.assertIsNone(mutate.while_to_dowhile(lines, 2, mutate.random.Random(1)))

    def test_last_call_gains_a_return(self):
        self.assertTrue(any('    return;' in text for text in self.results(mutate.tail_return)))


class PrologueProfileTests(unittest.TestCase):
    def test_frame_with_ra_saved_first(self):
        words = [0x27BDFFE0, 0xFFBF0010, 0xFFB00000]  # addiu sp,sp,-32; sd ra,16(sp); sd s0,0(sp)
        self.assertEqual(prologue_profile.classify(words), 'sd stride 16, ra first')

    def test_quadword_save_is_a_different_class(self):
        words = [0x27BDFFC0, 0x7FB10010, 0xFFBF0000, 0x7FB00020]  # sq s1; sd ra; sq s0
        self.assertTrue(prologue_profile.classify(words).startswith('sdsq'))

    def test_function_without_frame_has_no_class(self):
        self.assertIsNone(prologue_profile.classify([0x03E00008, 0x00000000]))


class VuDisassemblerTests(unittest.TestCase):
    def test_upper_nop(self):
        self.assertEqual(vudis.decode_upper(0x000002FF), 'nop')

    def test_lower_nop(self):
        self.assertEqual(vudis.decode_lower(0x8000033C, 0), 'nop')

    def test_upper_add_with_destination_mask(self):
        self.assertEqual(vudis.decode_upper(0x01C208E8), 'add.xyz vf3, vf1, vf2')

    def test_upper_broadcast_accumulator(self):
        self.assertEqual(vudis.decode_upper(0x01E1003C), 'addax.xyzw ACC, vf0, vf1x')

    def test_lower_load_quadword(self):
        self.assertEqual(vudis.decode_lower(0x01E11004, 0), 'lq.xyzw vf1, 4(vi2)')

    def test_lower_branch_target_is_relative_to_next_instruction(self):
        self.assertEqual(vudis.decode_lower(0x520117FE, 10), 'ibne vi1, vi2, L9')

    def test_lower_xgkick(self):
        self.assertEqual(vudis.decode_lower(0x80002EFC, 0), 'xgkick vi5')


class VolatileSlotTests(unittest.TestCase):
    SOURCE = ['void f(void *vifs)', '{', '    unsigned *header;', '    Unpack(vifs, &header);', '    header[1] = 5;', '}']

    def rewritten(self, lines, index):
        return mutate.volatile_slot(lines, index, mutate.random.Random(1))

    def test_store_through_an_escaped_pointer_rereads_the_slot(self):
        self.assertEqual(self.rewritten(self.SOURCE, 4)[4], '    (*(unsigned * volatile *)&header)[1] = 5;')

    def test_second_rewrite_undoes_the_first(self):
        once = self.rewritten(self.SOURCE, 4)
        self.assertEqual(self.rewritten(once, 4)[4], '    header[1] = 5;')

    def test_pointer_whose_address_never_escapes_is_left_alone(self):
        lines = ['void f(void)', '{', '    unsigned *header;', '    header[1] = 5;', '}']
        self.assertIsNone(self.rewritten(lines, 3))


class NeighborhoodTests(unittest.TestCase):
    SOURCE = 'void f(int *p)\n{\n    int a;\n    int b;\n    int c;\n    a = p[0];\n    b = p[1];\n    c = a + b;\n    p[2] = c;\n}'

    def test_every_order_of_three_declarations_is_offered(self):
        orders = neighborhood.declaration_orders(self.SOURCE)
        self.assertEqual(len({text.split('{')[1].split('a = ')[0] for text in orders}), 5)  # 3! - the original

    def test_orders_keep_the_function_body(self):
        for text in neighborhood.declaration_orders(self.SOURCE):
            self.assertEqual(sorted(text.split('\n')), sorted(self.SOURCE.split('\n')))

    def test_single_edits_reach_swapped_operands(self):
        self.assertTrue(any('c = b + a;' in text for text in neighborhood.single_edits(self.SOURCE, 4)))


class IdiomTests(unittest.TestCase):
    def test_volatile_slot_and_goto_are_found(self):
        text = '    (*(unsigned * volatile *)&p)[0] = 1;\n    goto top;\n'
        self.assertEqual(idioms.idioms_of(text), {'volatile slot read', 'goto loop'})

    def test_callees_leave_keywords_out(self):
        self.assertEqual(idioms.callees('    if (x) Draw(a);\n    while (y) Step(b);'), {'Draw', 'Step'})


class BoundaryTests(unittest.TestCase):
    ROWS = [{'address': '0x100000', 'size': '16', 'status': 'tried', 'best': '3'},
            {'address': '0x100010', 'size': '32', 'status': 'todo', 'best': ''},
            {'address': '0x100030', 'size': '8', 'status': 'todo', 'best': ''}]
    MERGE = [{'lead': '0x100000', 'end': '0x100030', 'members': '0x100000,0x100010', 'evidence': ''}]

    def test_group_becomes_one_function_with_the_whole_size(self):
        merged = boundaries.apply_merges([dict(row) for row in self.ROWS], self.MERGE)
        self.assertEqual([(row['address'], row['size']) for row in merged], [('0x100000', '48'), ('0x100030', '8')])

    def test_score_kept_from_the_partial_size_is_cleared(self):
        merged = boundaries.apply_merges([dict(row) for row in self.ROWS], self.MERGE)
        self.assertEqual(merged[0]['best'], '')

    def test_merging_twice_changes_nothing(self):
        once = boundaries.apply_merges([dict(row) for row in self.ROWS], self.MERGE)
        twice = boundaries.apply_merges([dict(row) for row in once], self.MERGE)
        self.assertEqual(once, twice)


class HarvestTests(unittest.TestCase):
    DRAFT = 'M2C_UNK helper(M2C_UNK);\nvoid f(void *arg0) {\n    return;\n}\n'

    def test_draft_is_wrapped_and_pointers_stop_being_void(self):
        text = harvest.build(self.DRAFT)
        self.assertIn('extern "C" {', text)
        self.assertIn('void f(s8 *arg0)', text)

    def test_draft_takes_the_shared_types(self):
        self.assertIn('#include "types.h"', harvest.build(self.DRAFT))

    def test_draft_declares_no_fixed_width_typedef(self):
        self.assertNotIn('typedef long', harvest.build(self.DRAFT))

    def test_draft_with_an_unhandled_instruction_is_refused(self):
        self.assertIsNone(harvest.build('M2C_ERROR(/* unknown instruction: ldl */);'))

    def test_callee_return_type_follows_the_signatures(self):
        text = harvest.build(self.DRAFT, {'helper': 'void'})
        self.assertIn('void helper(M2C_UNK);', text)


class HarvestRepairTests(unittest.TestCase):
    def test_assignment_gets_a_cast_to_the_type_the_compiler_names(self):
        text = 'void f(void) {\n    p = q;\n}'
        message = "x.cpp:2: assignment to `s8 *' from `int *'"
        self.assertIn('p = (s8 *)(q);', harvest.repair_once(text, message))

    def test_argument_gets_a_cast_to_the_parameter_type(self):
        text = 'void f(void) {\n    g(a, b);\n}'
        message = "x.cpp:2: passing `char *' as argument 2 of `g(int, s8 *)' changes signedness"
        self.assertIn('(s8 *)(b)', harvest.repair_once(text, message))

    def test_unknown_error_is_left_alone(self):
        self.assertIsNone(harvest.repair_once('void f(void) {\n}', 'x.cpp:1: parse error'))


class CreditAuditTests(unittest.TestCase):
    def test_empty_asm_is_a_barrier(self):
        self.assertEqual(credit_audit.tier_of(credit_audit.flags_of('asm volatile("" : "+f" (x));')), 'barrier')

    def test_register_pinned_local_is_a_barrier(self):
        self.assertEqual(credit_audit.tier_of(credit_audit.flags_of('    register int bits asm("$2");')), 'barrier')

    def test_vu0_instruction_alone_does_not_lower_the_tier(self):
        self.assertEqual(credit_audit.tier_of(credit_audit.flags_of('asm("lqc2 vf1, 0(%0)" : : "r" (p));')), 'plain')

    def test_other_instruction_in_asm_is_asm(self):
        self.assertEqual(credit_audit.tier_of(credit_audit.flags_of('asm("mtc1 %1, %0" : "=f" (r) : "r" (v));')), 'asm')

    def test_volatile_pointer_cast_is_its_own_tier(self):
        self.assertEqual(credit_audit.tier_of(credit_audit.flags_of('(*(unsigned * volatile *)&p)[0] = 1;')), 'volatile')

    def test_plain_source_is_plain(self):
        self.assertEqual(credit_audit.tier_of(credit_audit.flags_of('int f(int a) { return a + 1; }')), 'plain')


try:
    import callee_sigs
    import rabbitizer  # noqa: F401
except ImportError:
    callee_sigs = None


@unittest.skipIf(callee_sigs is None, 'needs rabbitizer and pyelftools (.venv)')
class CalleeSignatureTests(unittest.TestCase):
    CALL = 0x0C000000
    NOP = 0
    RETURN = 0x03E00008

    def test_result_read_after_the_call_is_an_int(self):
        words = [self.CALL, self.NOP, 0x00441021, self.RETURN, self.NOP]  # jal, nop, addu $v0, $v0, $a0
        self.assertEqual(callee_sigs.call_use(words, 0), 'int')

    def test_result_overwritten_before_use_is_unused(self):
        words = [self.CALL, self.NOP, 0x24020001, 0x00441021, self.RETURN, self.NOP]  # addiu $v0, $zero, 1 first
        self.assertEqual(callee_sigs.call_use(words, 0), 'unused')

    def test_float_result_is_read_from_f0(self):
        words = [self.CALL, self.NOP, 0xE7A00010, self.RETURN, self.NOP]  # swc1 $f0, 0x10($sp)
        self.assertEqual(callee_sigs.call_use(words, 0), 'float')

    def test_value_written_to_v0_before_return_marks_the_callee(self):
        words = [0x24020001, self.RETURN, self.NOP]  # addiu $v0, $zero, 1; jr $ra
        self.assertEqual(callee_sigs.returns_in_tail(words, 0, 3), (True, False))

    def test_callee_without_a_result_is_void(self):
        words = [0x27BDFFF0, 0x27BD0010, self.RETURN, self.NOP]  # no write to $v0 or $f0
        self.assertEqual(callee_sigs.returns_in_tail(words, 0, 4), (False, False))


    def test_argument_register_read_before_written_is_a_parameter(self):
        self.assertEqual(callee_sigs.params_read([0x00851021, self.RETURN, self.NOP], 0, 3), 2)  # addu $v0, $a0, $a1

    def test_argument_register_written_first_is_not(self):
        self.assertEqual(callee_sigs.params_read([0x24050001, 0x00851021, self.RETURN, self.NOP], 0, 4), 1)  # addiu $a1, $zero, 1 first

    def test_call_arities_count_arguments(self):
        text = '    Draw(a, b + 1, c);\n    Reset();\n    x = Pair(f(1), 2);'
        self.assertEqual([(name, count) for name, _, count in callee_sigs.call_arities(text)], [('Draw', 3), ('Reset', 0), ('Pair', 2), ('f', 1)])


class VuAssemblerTests(unittest.TestCase):
    def roundtrip(self, upper, lower, flags='', index=0):
        upper_text, lower_text = vudis.decode_upper(upper), vudis.decode_lower(lower, index)
        return vuasm.assemble_pair(upper_text, lower_text, flags, index)

    def test_arithmetic_with_broadcast_field(self):
        word = 0x000207BC | (0b1110 << 21)
        self.assertEqual(self.roundtrip(word, 0x8000033C), (0x8000033C, word))

    def test_load_with_negative_offset(self):
        lower = 0x00000000 | (0b1111 << 21) | (3 << 16) | (4 << 11) | (0x7FE)  # lq.xyzw vf3, -2(vi4)
        self.assertEqual(self.roundtrip(0x000002FF, lower)[0], lower)

    def test_branch_target_is_the_instruction_index(self):
        lower = 0x20 << 25 | 5  # b, 5 instructions past the next one
        self.assertEqual(vudis.decode_lower(lower, 10), 'b L16')
        self.assertEqual(vuasm.assemble_lower('b L16', 10), lower)

    def test_float_constant_sets_the_i_flag(self):
        lower, upper = vuasm.assemble_pair('nop', 'loi 1.5', 'i', 0)
        self.assertEqual((lower, upper >> 31), (0x3FC00000, 1))

    def test_unreproducible_instruction_is_kept_as_raw_words(self):
        data = bytes.fromhex('0000000000000000') + bytes.fromhex('3c03000700000003')  # a lower word the text cannot express
        lines, raw = vuasm.source_lines(data)
        self.assertEqual((raw, vuasm.assemble('\n'.join(lines))), (1, data))

    def test_listing_of_vudis_is_accepted(self):
        text = '    0  0x000  nop                                          | nop                                      [e]\n'
        self.assertEqual(vuasm.assemble(text), bytes.fromhex('3c030080ff020040'))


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


class SearchGuardTests(unittest.TestCase):
    CLEAN = 'int f(int *p)\n{\n    p[0] = 1;\n    return 0;\n}\n'

    def test_a_rewrite_that_adds_a_padding_local_is_not_accepted(self):
        worse = 'int f(int *p)\n{\n    int scratch[4];\n    p[0] = 1;\n    return 0;\n}\n'
        self.assertFalse(search_guard.accept(self.CLEAN, worse))

    def test_a_rewrite_that_adds_inline_asm_is_not_accepted(self):
        worse = 'int f(int *p)\n{\n    asm volatile("lqc2 vf1, 0(%0)" : : "r"(p));\n    return 0;\n}\n'
        self.assertIn('banned', [kind for kind, _ in search_guard.new_findings(self.CLEAN, worse)])

    def test_a_finding_the_current_source_already_has_does_not_block_a_rewrite(self):
        old = 'int f(int *p)\n{\n    int newline = 10;\n    p[0] = newline;\n    p[1] = newline;\n    return 0;\n}\n'
        new = old.replace('p[1] = newline;', 'p[2] = newline;')
        self.assertTrue(search_guard.accept(old, new))

    def test_a_clean_rewrite_is_accepted(self):
        self.assertTrue(search_guard.accept(self.CLEAN, self.CLEAN.replace('p[0] = 1;', 'p[0] = 2;')))

    def test_a_wall_is_skipped_unless_the_environment_says_otherwise(self):
        wall = next(iter(status.rows()))
        os.environ.pop('SEARCH_INCLUDE_WALLS', None)
        self.assertTrue(search_guard.skipped(wall).startswith('wall'))
        os.environ['SEARCH_INCLUDE_WALLS'] = '1'
        try:
            self.assertIsNone(search_guard.skipped(wall))
        finally:
            os.environ.pop('SEARCH_INCLUDE_WALLS')

    def test_a_permanent_blocker_is_skipped(self):
        import csv
        with open(search_guard.BLOCKERS, encoding='utf-8') as handle:
            blocker = int(next(csv.DictReader(handle, delimiter='\t'))['address'], 16)
        self.assertTrue(search_guard.skipped(blocker).startswith('permanent blocker'))

    def test_a_function_whose_source_holds_inline_asm_is_skipped(self):
        import tempfile
        saved = search_guard.LAB
        with tempfile.TemporaryDirectory() as lab:
            folder = os.path.join(lab, 'data', 'matching', 'src', 'fn')
            os.makedirs(folder)
            with open(os.path.join(folder, '000010.cpp'), 'w', encoding='utf-8') as handle:
                handle.write('void f()\n{\n    asm volatile("lqc2 vf1, 0(%0)" : : "r"(0));\n}\n')
            with open(os.path.join(folder, '000020.cpp'), 'w', encoding='utf-8') as handle:
                handle.write('int g(int x)\n{\n    return x + 1;\n}\n')
            search_guard.LAB = lab
            try:
                self.assertTrue(search_guard.banned_source(0x10).startswith('banned construct'))
                self.assertIsNone(search_guard.banned_source(0x20))
                self.assertIsNone(search_guard.banned_source(0x30))
            finally:
                search_guard.LAB = saved

    def test_the_committed_status_registry_is_valid(self):
        self.assertEqual(status.problems(), [])


class BoundarySuspectTests(unittest.TestCase):
    BASE = 0x1000
    JR, POP, PUSH, NOP, LW = 0x03E00008, 0x27BD0030, 0x27BDFFD0, 0, 0x8C820244

    def find(self, words, rows):
        return [(name, reason.split(':')[0]) for _, name, _, reason in boundary_suspects.suspects(rows, words, self.BASE)]

    def test_a_function_that_ends_at_jr_before_a_stack_pop_is_a_delay_slot_cut(self):
        words = [self.PUSH] + [self.NOP] * 18 + [self.JR, self.POP, self.NOP, self.JR, self.LW]
        rows = [(self.BASE, 80, 'Cut'), (self.BASE + 80, 16, 'Next')]
        self.assertEqual(self.find(words, rows), [('Cut', 'delay slot cut'), ('Next', 'epilogue tail')])  # the piece after the cut is the epilogue

    def test_an_eight_byte_piece_with_jr_and_a_stack_pop_is_an_epilogue_tail(self):
        words = [self.PUSH, self.NOP, self.JR, self.POP, self.NOP, self.NOP]
        self.assertEqual(self.find(words, [(self.BASE, 8, 'Body'), (self.BASE + 8, 8, 'Tail')]), [('Tail', 'epilogue tail')])

    def test_a_small_getter_is_not_a_suspect(self):
        words = [self.JR, self.LW]
        self.assertEqual(self.find(words, [(self.BASE, 8, 'Getter')]), [])


class DeadConstantOrderTests(unittest.TestCase):
    STORES = ['  a = -1;', '  b = 0;', '  c = -1;', '  d = -60;', '  e = -1;', '  f = -60;', '  g = x;']

    def test_the_last_store_of_a_constant_moves_to_the_front_of_its_group(self):
        first = permute_stores.dead_constant_orders(self.STORES)[0]
        self.assertEqual([first[index] for index in (0, 2, 4)], ['  e = -1;', '  a = -1;', '  c = -1;'])

    def test_stores_of_other_values_and_single_constants_stay_in_place(self):
        for order in permute_stores.dead_constant_orders(self.STORES):
            self.assertEqual((order[1], order[6]), ('  b = 0;', '  g = x;'))

    def test_a_region_without_a_repeated_constant_has_no_candidates(self):
        self.assertEqual(permute_stores.dead_constant_orders(['  a = 1;', '  b = 2;', '  c = x;']), [])

    def test_no_candidate_equals_the_input(self):
        self.assertNotIn(self.STORES, permute_stores.dead_constant_orders(self.STORES))


class ClassifyDiffsTests(unittest.TestCase):
    def test_a_diff_with_no_hunk_is_stale_not_follows(self):
        self.assertEqual(classify_diffs.class_of(0, [], 0), ('stale', ''))

    def test_a_branch_offset_only_hunk_is_follows(self):
        hunk = (['beq $a0, $zero, . + 4 + (0x3 << 2)'], ['beq $a0, $zero, . + 4 + (0x4 << 2)'])
        self.assertEqual(classify_diffs.class_of(2, [hunk], 0)[0], 'follows')

    def test_a_register_only_hunk_is_register(self):
        hunk = (['addu $v0, $a0, $a1'], ['addu $v1, $a0, $a1'])
        self.assertEqual(classify_diffs.class_of(1, [hunk], 0), ('register', 'register'))


class MovablesFlagTests(unittest.TestCase):
    def test_a_listed_function_is_compiled_with_the_flag(self):
        self.assertTrue(compile_unit.movables_for(0x20C0E8))

    def test_an_unlisted_function_is_not(self):
        self.assertFalse(compile_unit.movables_for(0x100000))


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



class RodataFileTests(unittest.TestCase):
    """make_data_files.py --section rodata: const globals, jump tables and owned ranges left out. Synthetic labels; retail bytes patched."""

    def setUp(self):
        import make_data_files
        self.module = make_data_files
        self.bytes = {}
        original = make_data_files.retail_bytes
        make_data_files.retail_bytes = lambda address, size: b''.join(self.bytes.get(address + offset, b'\0') for offset in range(size))
        self.addCleanup(setattr, make_data_files, 'retail_bytes', original)

    def put_word(self, address, value):
        for offset, byte in enumerate(struct.pack('<I', value)):
            self.bytes[address + offset] = bytes([byte])

    def test_rodata_scalar_is_an_extern_const(self):
        self.put_word(0x2A0000, 0x3FC00000)
        label = {'name': 'D_002A0000', 'address': 0x2A0000, 'items': [(0x2A0000, '.float', '1.5')]}
        text, _ = self.module.make_source('rodata/x', 0x2A0000, 4, {}, set(), labels=[label], section='rodata')
        self.assertIn('extern const float D_002A0000 = 1.5f;', text)

    def test_rodata_address_table_is_a_const_pointer_array(self):
        self.put_word(0x2A0000, 0x100000)
        label = {'name': 'D_002A0000', 'address': 0x2A0000, 'items': [(0x2A0000, '.word', 'Foo'), (0x2A0004, '.word', '0x00000000')]}
        text, _ = self.module.make_source('rodata/x', 0x2A0000, 8, {'Foo': 0x100000}, {'Foo'}, labels=[label], section='rodata')
        self.assertIn('extern void *const D_002A0000[2] = {(void *)Foo, 0};', text)

    def test_a_jump_table_is_not_typed(self):
        label = {'name': 'jtbl_002A0000', 'address': 0x2A0000, 'items': [(0x2A0000, '.word', '.L00131230')]}
        self.assertEqual(self.module.build_runs(label, 0x2A0004, {}, set()), 'a jump table (its entries are code labels)')

    def test_rodata_refuses_a_long_plain_word_array(self):
        label = {'name': 'D_002A0000', 'address': 0x2A0000, 'items': [(0x2A0000 + 4 * index, '.word', '0x00000001') for index in range(65)]}
        text, why = self.module.make_source('rodata/x', 0x2A0000, 260, {}, set(), labels=[label], section='rodata')
        self.assertEqual((text, why), (None, 'D_002A0000: a plain word array over 64 elements needs a type from the code that reads it'))

    def test_a_long_byte_array_is_untyped(self):
        self.assertEqual(self.module.untyped([('byte', ['0'] * 65, 65, set())]), 'a byte array over 64 elements is a dump')

    def test_an_address_table_is_typed(self):
        self.assertIsNone(self.module.untyped([('w4', ['0'] * 100, 400, {'Foo'})]))

    def test_an_owned_label_cuts_the_groups(self):
        labels = [{'name': f'D_{address:08X}', 'address': address, 'items': [(address, '.float', '1.0')]} for address in (0x2A0000, 0x2A0004, 0x2A0008)]
        original = self.module.parse_piece
        self.module.parse_piece = lambda name: labels
        self.addCleanup(setattr, self.module, 'parse_piece', original)
        groups, skipped = self.module.groups_of('rodata/x', 0x2A0000, 12, {}, set(), owned=[(0x2A0004, 0x2A0008)])
        self.assertEqual(([(start, size) for start, size, _ in groups], [row[0] for row in skipped]),
                         ([(0x2A0000, 4), (0x2A0008, 4)], ['D_002A0004']))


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


class DelaySlotTests(unittest.TestCase):
    """scripts/build/delay_slots.py: a volatile store directly before a reorder-mode jump moves into its slot (docs/build/assembler.md "Delay slots of the SDK range")."""
    VOLATILE_STORE = '\t#.set\tvolatile\n\tsw\t$0,0($3)\n\t#.set\tnovolatile\n'

    def test_a_volatile_store_before_a_call_moves_into_its_slot(self):
        filled = delay_slots.fill('x:\n' + self.VOLATILE_STORE + '\tjal\tInitIpu\n')
        self.assertIn('\t.set\tnoreorder\n\tjal\tInitIpu\n\tsw\t$0,0($3)\n\t.set\treorder', filled)

    def test_a_plain_store_stays_before_its_call(self):
        text = 'x:\n\tsw\t$0,0($3)\n\tjal\tInitIpu\n'
        self.assertEqual(delay_slots.fill(text), text)

    def test_a_volatile_store_with_an_instruction_before_the_call_stays(self):
        text = 'x:\n' + self.VOLATILE_STORE + '\tli\t$2,1\n\tjal\tInitIpu\n'
        self.assertEqual(delay_slots.fill(text), text)

    def test_a_store_in_noreorder_mode_stays(self):
        text = 'x:\n\t.set\tnoreorder\n' + self.VOLATILE_STORE + '\tjal\tInitIpu\n\tnop\n'
        self.assertEqual(delay_slots.fill(text), text)

    def test_a_store_of_the_return_address_stays(self):
        text = 'x:\n' + self.VOLATILE_STORE.replace('$0,0($3)', '$31,0($3)') + '\tjal\tInitIpu\n'
        self.assertEqual(delay_slots.fill(text), text)

    def test_a_store_to_a_constant_keeps_the_assemblers_lui_before_the_call(self):
        filled = delay_slots.fill('x:\n\t#.set\tvolatile\n\tsw\t$3,0x1000b000\n\t#.set\tnovolatile\n\tjal\tf\n')
        self.assertIn('\tlui\t$1,4097\n\tjal\tf\n\tsw\t$3,-20480($1)', filled)


class SourceTreeTests(unittest.TestCase):
    TEXT = 'struct S { int a; };\nint g(int);\nint f(struct S *s, int a)\n{\n    int x = a + 1;\n    int y;\n    y = s->a;\n    s->a = x;\n    g(y);\n    return x;\n}\n'

    def statements(self):
        source = source_tree.Source(self.TEXT)
        return source, source.body.parts['statements']

    def test_reads_the_last_function_and_its_statements(self):
        source, statements = self.statements()
        self.assertEqual([statement.kind for statement in statements], ['declaration', 'declaration', 'expression', 'expression', 'expression', 'return'])

    def test_locals_are_tracked_by_name(self):
        source, statements = self.statements()
        self.assertFalse(source.effects(statements[0]).conflicts(source.effects(statements[1])))

    def test_a_read_of_what_another_writes_conflicts(self):
        source, statements = self.statements()
        self.assertTrue(source.effects(statements[0]).conflicts(source.effects(statements[3])))

    def test_a_memory_store_conflicts_with_a_memory_read(self):
        source, statements = self.statements()
        self.assertTrue(source.effects(statements[2]).conflicts(source.effects(statements[3])))

    def test_a_call_conflicts_with_a_memory_store(self):
        source, statements = self.statements()
        self.assertTrue(source.effects(statements[3]).conflicts(source.effects(statements[4])))

    def test_a_return_is_never_moved(self):
        source, statements = self.statements()
        self.assertTrue(source.effects(statements[5]).control)

    def test_a_cast_to_a_pointer_parses(self):
        source = source_tree.Source('void *f(void)\n{\n    UNKNOWN *p = (UNKNOWN *)Make(4);\n    return p;\n}\n')
        self.assertEqual(source.body.parts['statements'][0].parts['declarators'][0].initializer.kind, 'cast')


class MeaningRewriteTests(unittest.TestCase):
    """Each rewrite of meaning_rewrites.py on a small source: the exact text it gives, and the cases it must refuse."""

    def rewritten(self, name, text):
        return [new for _, new in meaning_rewrites.rewrites(text, {name})]

    def test_move_statement_moves_an_independent_declaration(self):
        text = 'void f(int *p, int a, int b)\n{\n    int x = a + 1;\n    int y = b + 2;\n    p[0] = x;\n    p[1] = y;\n}\n'
        self.assertIn('void f(int *p, int a, int b)\n{\n    int y = b + 2;\n    int x = a + 1;\n    p[0] = x;\n    p[1] = y;\n}\n', self.rewritten('move_statement', text))

    def test_move_statement_never_moves_a_use_above_its_definition(self):
        text = 'void f(int *p, int a)\n{\n    int x = a + 1;\n    p[0] = x;\n}\n'
        self.assertEqual(self.rewritten('move_statement', text), [])

    def test_move_statement_never_swaps_a_store_and_a_load(self):
        text = 'void f(int *p, int *q, int a)\n{\n    p[0] = a;\n    a = q[0];\n    p[1] = a;\n}\n'
        self.assertEqual(self.rewritten('move_statement', text), [])

    def test_loop_forms_while_with_init_and_step_as_for(self):
        text = 'int f(int *p, int n)\n{\n    int i;\n    int s = 0;\n    i = 0;\n    while (i < n) {\n        s += p[i];\n        i++;\n    }\n    return s;\n}\n'
        self.assertIn('int f(int *p, int n)\n{\n    int i;\n    int s = 0;\n    for (i = 0; i < n; i++) {\n        s += p[i];\n    }\n    return s;\n}\n',
                      self.rewritten('loop_forms', text))

    def test_loop_forms_known_first_test_as_do_while(self):
        text = 'int f(void)\n{\n    int i;\n    int s = 0;\n    for (i = 0; i < 4; i++) {\n        s += i;\n    }\n    return s;\n}\n'
        self.assertIn('int f(void)\n{\n    int i;\n    int s = 0;\n    i = 0;\n    do {\n        s += i;\n        i++;\n    } while (i < 4);\n    return s;\n}\n',
                      self.rewritten('loop_forms', text))

    def test_loop_forms_keeps_a_loop_with_continue(self):
        text = 'int f(int *p, int n)\n{\n    int i;\n    i = 0;\n    while (i < n) {\n        if (p[i]) continue;\n        i++;\n    }\n    return i;\n}\n'
        self.assertFalse([new for new in self.rewritten('loop_forms', text) if 'for (i = 0;' in new])

    def test_ternary_assignment_if_else_as_ternary(self):
        text = 'int f(int a, int b)\n{\n    int x;\n    if (a < b)\n        x = a;\n    else\n        x = b;\n    return x;\n}\n'
        self.assertIn('int f(int a, int b)\n{\n    int x;\n    x = (a < b) ? a : b;\n    return x;\n}\n', self.rewritten('ternary_assignment', text))

    def test_ternary_assignment_refuses_values_of_two_kinds(self):
        text = 'float f(int a, int b, float c)\n{\n    float x;\n    if (a < b)\n        x = a;\n    else\n        x = c;\n    return x;\n}\n'
        self.assertEqual(self.rewritten('ternary_assignment', text), [])

    def test_early_return_final_if_as_an_early_return(self):
        text = 'void g(int);\nvoid f(int b)\n{\n    g(1);\n    if (b) {\n        g(3);\n    }\n}\n'
        self.assertIn('void g(int);\nvoid f(int b)\n{\n    g(1);\n    if (!b)\n        return;\n    g(3);\n}\n', self.rewritten('early_return', text))

    def test_compound_assignment_both_ways(self):
        text = 'void f(int *p, int a)\n{\n    int x = a;\n    x = x << 2;\n    p[0] -= a + 1;\n    p[1] = x;\n}\n'
        found = self.rewritten('compound_assignment', text)
        self.assertIn('void f(int *p, int a)\n{\n    int x = a;\n    x <<= 2;\n    p[0] -= a + 1;\n    p[1] = x;\n}\n', found)
        self.assertIn('void f(int *p, int a)\n{\n    int x = a;\n    x = x << 2;\n    p[0] = p[0] - (a + 1);\n    p[1] = x;\n}\n', found)

    def test_commute_operands_keeps_the_polynomial(self):
        """mutate.py's textual commute turned `a * b + c` into `a * c + b` (asinf, docs/IDEAS.md); the parsed one cannot."""
        found = self.rewritten('commute_operands', 'float f(float a, float b, float c)\n{\n    return a * b + c;\n}\n')
        self.assertEqual(sorted(new.split('return ')[1].split(';')[0] for new in found), ['b * a + c', 'c + a * b'])

    def test_declaration_placement_sinks_into_the_first_assignment(self):
        text = 'void g(int);\nvoid f(int a)\n{\n    int y;\n    g(a);\n    y = a + 1;\n    g(y);\n}\n'
        self.assertIn('void g(int);\nvoid f(int a)\n{\n    g(a);\n    int y = a + 1;\n    g(y);\n}\n', self.rewritten('declaration_placement', text))

    def test_declaration_placement_hoists_to_the_function_top(self):
        text = 'void g(int);\nvoid f(int a)\n{\n    g(a);\n    int x = a * 2;\n    g(x);\n}\n'
        self.assertIn('void g(int);\nvoid f(int a)\n{\n    int x;\n    g(a);\n    x = a * 2;\n    g(x);\n}\n', self.rewritten('declaration_placement', text))

    def test_const_local(self):
        text = 'void g(int);\nvoid f(int a)\n{\n    int x = a * 2;\n    g(x);\n}\n'
        self.assertEqual(self.rewritten('const_local', text), ['void g(int);\nvoid f(int a)\n{\n    const int x = a * 2;\n    g(x);\n}\n'])

    def test_const_local_refuses_an_assigned_local(self):
        text = 'void g(int);\nvoid f(int a)\n{\n    int x = a * 2;\n    x++;\n    g(x);\n}\n'
        self.assertEqual(self.rewritten('const_local', text), [])

    def test_pointer_reference(self):
        text = 'struct S { int a; int b; };\nvoid f(struct S *s)\n{\n    struct S *p = s;\n    p->a = 1;\n    p->b = 2;\n}\n'
        self.assertEqual(self.rewritten('pointer_reference', text), ['struct S { int a; int b; };\nvoid f(struct S *s)\n{\n    struct S &p = *s;\n    p.a = 1;\n    p.b = 2;\n}\n'])

    def test_argument_local_takes_the_callee_parameter_type(self):
        text = 'struct S { int a; };\nvoid g(unsigned value, int count);\nvoid f(struct S *s)\n{\n    g(s->a, 2);\n}\n'
        self.assertEqual(self.rewritten('argument_local', text),
                         ['struct S { int a; };\nvoid g(unsigned value, int count);\nvoid f(struct S *s)\n{\n    unsigned argument = s->a;\n    g(argument, 2);\n}\n'])

    def test_argument_local_refuses_a_second_call(self):
        text = 'int h(void);\nvoid g(int value, int count);\nstruct S { int a; };\nvoid f(struct S *s)\n{\n    g(s->a, h());\n}\n'
        self.assertEqual(self.rewritten('argument_local', text), [])

    def test_switch_if_chain_switch_as_chain(self):
        text = 'int f(int k)\n{\n    int r;\n    switch (k) {\n    case 0:\n        r = 5;\n        break;\n    case 1:\n    case 2:\n        r = 6;\n        break;\n    default:\n        r = 7;\n        break;\n    }\n    return r;\n}\n'
        self.assertIn('int f(int k)\n{\n    int r;\n    if (k == 0) {\n        r = 5;\n    } else if (k == 1 || k == 2) {\n        r = 6;\n    } else {\n        r = 7;\n    }\n    return r;\n}\n',
                      self.rewritten('switch_if_chain', text))

    def test_switch_if_chain_refuses_a_fall_through(self):
        text = 'int f(int k)\n{\n    int r = 0;\n    switch (k) {\n    case 0:\n        r = 5;\n    case 1:\n        r += 6;\n        break;\n    }\n    return r;\n}\n'
        self.assertEqual(self.rewritten('switch_if_chain', text), [])

    def test_switch_if_chain_chain_as_switch(self):
        text = 'int f(int r)\n{\n    if (r == 5)\n        return 1;\n    else if (r == 6)\n        return 2;\n    return 0;\n}\n'
        self.assertIn('int f(int r)\n{\n    switch (r) {\n    case 5:\n        return 1;\n    case 6:\n        return 2;\n    }\n    return 0;\n}\n', self.rewritten('switch_if_chain', text))

    def test_pointer_walk_drops_the_counter(self):
        text = 'int f(int *table, int n)\n{\n    int s = 0;\n    for (int i = 0; i < n; i++) {\n        s += table[i];\n    }\n    return s;\n}\n'
        self.assertIn('int f(int *table, int n)\n{\n    int s = 0;\n    for (int *element = table; element < table + n; element++) {\n        s += (*element);\n    }\n    return s;\n}\n',
                      self.rewritten('pointer_walk', text))

    def test_element_pointer(self):
        text = 'struct S { int a; int b; };\nextern struct S items[8];\nvoid f(int i)\n{\n    items[i].a = 1;\n    items[i].b = 2;\n}\n'
        self.assertEqual(self.rewritten('element_pointer', text),
                         ['struct S { int a; int b; };\nextern struct S items[8];\nvoid f(int i)\n{\n    struct S *element = &items[i];\n    element->a = 1;\n    element->b = 2;\n}\n'])

    def test_reuse_variable_merges_two_lives(self):
        text = 'int g(void);\nvoid h(int);\nvoid f(void)\n{\n    int a;\n    int b;\n    a = g();\n    h(a);\n    b = g();\n    h(b);\n}\n'
        self.assertIn('int g(void);\nvoid h(int);\nvoid f(void)\n{\n    int a;\n    a = g();\n    h(a);\n    a = g();\n    h(a);\n}\n', self.rewritten('reuse_variable', text))

    def test_reuse_variable_splits_a_life(self):
        text = 'int g(void);\nvoid h(int);\nvoid f(void)\n{\n    int a;\n    a = g();\n    h(a);\n    a = g();\n    h(a);\n}\n'
        self.assertIn('int g(void);\nvoid h(int);\nvoid f(void)\n{\n    int a;\n    a = g();\n    h(a);\n    int a2 = g();\n    h(a2);\n}\n', self.rewritten('reuse_variable', text))

    def test_reuse_variable_refuses_lives_in_one_loop(self):
        text = 'int g(void);\nvoid h(int);\nvoid f(int n)\n{\n    int a;\n    int b;\n    while (n--) {\n        h(a);\n        a = g();\n        b = g();\n        h(b);\n    }\n}\n'
        self.assertFalse([new for new in self.rewritten('reuse_variable', text) if 'merged' in new or 'int b;' not in new])

    def test_test_in_each_arm(self):
        text = 'int F(void);\nint G(void);\nvoid S(void);\nvoid f(int a)\n{\n    int hit;\n    if (a) {\n        hit = F();\n    } else {\n        hit = G();\n    }\n    if (hit)\n        S();\n}\n'
        self.assertIn('int F(void);\nint G(void);\nvoid S(void);\nvoid f(int a)\n{\n    int hit;\n    if (a) {\n        hit = F();\n        if (hit)\n            S();\n    } else {\n'
                      '        hit = G();\n        if (hit)\n            S();\n    }\n}\n', self.rewritten('test_in_each_arm', text))

    def test_case_order_sets_the_value_in_every_group(self):
        text = 'void g(int);\nvoid f(int k, int *p)\n{\n    int n;\n    n = 0;\n    switch (k) {\n    case 0:\n        g(1);\n        break;\n    case 1:\n        g(2);\n        break;\n    }\n    *p = n;\n}\n'
        self.assertIn('void g(int);\nvoid f(int k, int *p)\n{\n    int n;\n    switch (k) {\n    case 0:\n        n = 0;\n        g(1);\n        break;\n    case 1:\n        n = 0;\n        g(2);\n'
                      '        break;\n    default:\n        n = 0;\n        break;\n    }\n    *p = n;\n}\n', self.rewritten('case_order', text))

    def test_repeat_expression(self):
        text = 'struct S { int a; int b; };\nvoid f(struct S *s, int *out)\n{\n    int x = s->a + 1;\n    int y = s->a + 2;\n    out[0] = x * y;\n}\n'
        self.assertEqual(self.rewritten('repeat_expression', text),
                         ['struct S { int a; int b; };\nvoid f(struct S *s, int *out)\n{\n    int value = s->a;\n    int x = value + 1;\n    int y = value + 2;\n    out[0] = x * y;\n}\n'])

    def test_repeat_expression_never_crosses_a_call_that_may_write_it(self):
        """The first version hoisted `sp[1]` above the call that writes it through `&sp[1]` (found on 0x1BCCE0's draft)."""
        text = 'int g(float *);\nvoid f(float *out)\n{\n    float sp[2];\n    if (g(&sp[1])) {\n        out[0] = sp[1] * 2.0f;\n        out[1] = sp[1];\n    }\n}\n'
        self.assertEqual(self.rewritten('repeat_expression', text), [])

    def test_repeat_expression_refuses_a_store_that_may_alias(self):
        text = 'struct S { int a; };\nvoid f(struct S *s, int *out)\n{\n    out[0] = s->a + 1;\n    out[1] = s->a + 2;\n}\n'
        self.assertEqual(self.rewritten('repeat_expression', text), [])

    def test_inline_constant_local(self):
        text = 'void g(float);\nvoid f(void)\n{\n    float half = 1;\n    g(half);\n    g(half);\n}\n'
        self.assertEqual(self.rewritten('inline_constant_local', text), ['void g(float);\nvoid f(void)\n{\n    g(1.0f);\n    g(1.0f);\n}\n'])

    def test_no_rewrite_adds_inline_asm_or_volatile(self):
        self.assertEqual(meaning_rewrites.forbidden('int x;', 'volatile int x;'), ['volatile'])

    def test_labels_turn_the_regrouping_rewrites_off(self):
        text = 'void g(int);\nvoid f(int b)\n{\n    if (b) {\n        goto done;\n    }\n    g(1);\ndone:\n    g(2);\n}\n'
        self.assertEqual(self.rewritten('early_return', text), [])


class SiteSearchTests(unittest.TestCase):
    """Each generator of sitesearch.py on a small source: the exact candidate it writes."""

    def candidates(self, name, text):
        return [new for _, _, _, new in sitesearch.candidates(text, {name})]

    def test_store_in_both_arms(self):
        text = 'void g(int);\nvoid f(int a, int *p)\n{\n    int x;\n    x = 0;\n    if (a) {\n        g(1);\n    } else {\n        g(2);\n    }\n    *p = x;\n}\n'
        self.assertIn('void g(int);\nvoid f(int a, int *p)\n{\n    int x;\n    if (a) {\n        x = 0;\n        g(1);\n    } else {\n        x = 0;\n        g(2);\n    }\n    *p = x;\n}\n',
                      self.candidates('store_in_both_arms', text))

    def test_store_in_both_arms_refuses_a_test_that_reads_the_store(self):
        text = 'void g(int);\nvoid f(int a)\n{\n    int x;\n    x = a;\n    if (x) {\n        g(1);\n    }\n    g(x);\n}\n'
        self.assertEqual(self.candidates('store_in_both_arms', text), [])

    def test_read_once_local(self):
        text = 'struct S { int a; int b; };\nvoid f(struct S *s, int *out)\n{\n    *out = s->a + s->b;\n}\n'
        self.assertIn('struct S { int a; int b; };\nvoid f(struct S *s, int *out)\n{\n    int a2 = s->a;\n    *out = a2 + s->b;\n}\n', self.candidates('read_once_local', text))

    def test_clamp_forms(self):
        text = 'int f(int c)\n{\n    int v;\n    v = c;\n    if (v > 10)\n        v = 10;\n    return v;\n}\n'
        found = self.candidates('clamp_forms', text)
        self.assertIn('int f(int c)\n{\n    int v;\n    v = 10;\n    if (c <= 10)\n        v = c;\n    return v;\n}\n', found)
        self.assertIn('int f(int c)\n{\n    int v;\n    v = (c > 10) ? 10 : c;\n    return v;\n}\n', found)

    def test_flag_as_value(self):
        text = 'int f(int a, int b)\n{\n    int flag = 0;\n    if (a < b && b < 8)\n        flag = 1;\n    return flag;\n}\n'
        self.assertEqual(self.candidates('flag_as_value', text), ['int f(int a, int b)\n{\n    int flag = a < b && b < 8;\n    return flag;\n}\n'])

    def test_countdown_loops(self):
        text = 'void g(void);\nvoid f(int n)\n{\n    int i;\n    for (i = 0; i < n; i++) {\n        g();\n    }\n}\n'
        headers = sorted(new.split('\n')[4].strip() for new in self.candidates('countdown_loops', text))
        self.assertEqual(headers, ['for (i = n; --i >= 0;) {', 'for (i = n; i > 0; i--) {', 'for (i = n; i-- > 0;) {'])

    def test_countdown_loops_refuses_a_counter_the_body_reads(self):
        text = 'void g(int);\nvoid f(int n)\n{\n    int i;\n    for (i = 0; i < n; i++) {\n        g(i);\n    }\n}\n'
        self.assertEqual(self.candidates('countdown_loops', text), [])

    def test_copy_after_join(self):
        text = 'struct N { struct N *next; int v; };\nint f(struct N *c)\n{\n    while (c->v != 0) {\n        c = c->next;\n    }\n    return c->v + 1;\n}\n'
        self.assertEqual(self.candidates('copy_after_join', text),
                         ['struct N { struct N *next; int v; };\nint f(struct N *c)\n{\n    while (c->v != 0) {\n        c = c->next;\n    }\n    struct N *last = c;\n    return last->v + 1;\n}\n'])

    def test_empty_case(self):
        text = 'void g(int);\nvoid f(int k)\n{\n    switch (k) {\n    case 1:\n        g(1);\n        break;\n    case 3:\n        g(3);\n        break;\n    }\n}\n'
        self.assertIn('void g(int);\nvoid f(int k)\n{\n    switch (k) {\n    case 1:\n        g(1);\n        break;\n    case 3:\n        g(3);\n        break;\n    case 2:\n        break;\n    }\n}\n',
                      self.candidates('empty_case', text))

    def test_empty_case_refuses_a_switch_with_a_default(self):
        text = 'void g(int);\nvoid f(int k)\n{\n    switch (k) {\n    case 1:\n        g(1);\n        break;\n    default:\n        g(0);\n        break;\n    }\n}\n'
        self.assertEqual(self.candidates('empty_case', text), [])


class TreeSearchTests(unittest.TestCase):
    def candidate(self, label, score):
        return tsearch.Candidate('x', label, tsearch.Candidate('start'), score)

    def test_interleaved_tries_every_kind_first(self):
        pool = [self.candidate('move_statement@1', None), self.candidate('move_statement@2', None), self.candidate('loop_forms@3', None)]
        self.assertEqual([candidate.label for candidate in tsearch.interleaved(pool)], ['move_statement@1', 'loop_forms@3', 'move_statement@2'])

    def test_next_beam_prefers_another_kind_at_an_equal_score(self):
        judged = [self.candidate('move_statement@1', 4), self.candidate('move_statement@2', 4), self.candidate('loop_forms@3', 4), self.candidate('case_order@4', 9)]
        self.assertEqual([candidate.label for candidate in tsearch.next_beam(judged, 2)], ['move_statement@1', 'loop_forms@3'])


class PublishedRegressionTests(unittest.TestCase):
    """scripts/matching/export_nonmatching.py published_regressions: a published near miss that got worse or vanished is named."""

    def test_a_worse_score_is_named(self):
        self.assertEqual(export_nonmatching.published_regressions({'0X19DF70': ('PresetJtAccelPipe', 16)}, {'0X19DF70': 95}),
                         [('0X19DF70', 'PresetJtAccelPipe', 16, 95)])

    def test_a_vanished_source_is_named(self):
        self.assertEqual(export_nonmatching.published_regressions({'0X19DF70': ('PresetJtAccelPipe', 16)}, {}),
                         [('0X19DF70', 'PresetJtAccelPipe', 16, None)])

    def test_an_equal_or_better_score_is_not_named(self):
        self.assertEqual(export_nonmatching.published_regressions({'0X1': ('A', 5), '0X2': ('B', 5)}, {'0X1': 5, '0X2': 3}), [])

    def test_the_names_come_by_address(self):
        names = export_nonmatching.published_regressions({'0X20': ('B', 1), '0X10': ('A', 1)}, {})
        self.assertEqual([entry[0] for entry in names], ['0X10', '0X20'])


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


class OriginalDataTests(unittest.TestCase):
    """scripts/build/original_data.py: the data no C global can define is left out of the data units (config/us/original_data.tsv)."""
    ROWS = [{'name': 'irx', 'address': 0x1000, 'size': 0x100, 'kind': 'iop-modules', 'why': ''},
            {'name': 'kernel', 'address': 0x2040, 'size': 0x20, 'kind': 'kernel-code', 'why': ''}]

    def test_a_whole_section_is_recognised(self):
        self.assertTrue(original_data.covers_section(self.ROWS, 0x1000, 0x100))

    def test_a_range_inside_a_section_is_not_a_section(self):
        self.assertFalse(original_data.covers_section(self.ROWS, 0x2000, 0x100))

    def test_a_range_is_cut_out_of_the_gap_that_holds_it(self):
        self.assertEqual(original_data.without_ranges([(0x2000, 0x100, False)], self.ROWS[1:]), [(0x2000, 0x40, False), (0x2060, 0xA0, False)])

    def test_a_piece_without_a_range_is_kept_whole(self):
        self.assertEqual(original_data.without_ranges([(0x3000, 0x100, False)], self.ROWS), [(0x3000, 0x100, False)])

    def test_a_range_inside_what_c_owns_raises(self):
        with self.assertRaises(ValueError):
            original_data.without_ranges([(0x2000, 0x100, True)], self.ROWS[1:])

    def test_a_range_that_starts_a_piece_leaves_the_rest(self):
        self.assertEqual(original_data.without_ranges([(0x2040, 0x40, False)], self.ROWS[1:]), [(0x2060, 0x20, False)])

    def test_the_summary_counts_the_bytes_left_out(self):
        self.assertEqual(original_data.summary(self.ROWS)['bytes'], 0x120)

    def test_the_table_of_the_repository_has_whole_rows(self):
        rows = original_data.read(os.path.join(os.path.dirname(HERE), 'config', 'us', 'original_data.tsv'))
        self.assertEqual({row['name'] for row in rows} >= {'vutext', 'irx'}, True)
        self.assertTrue(all(row['size'] > 0 and row['address'] > 0 for row in rows))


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
    ROOT = os.path.dirname(HERE)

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


class ZeroObjectTests(unittest.TestCase):
    """scripts/build/zero_objects.py: a whole file's zero-initialised object that retail keeps as zeros inside .rodata counts as matched data."""

    def retail(self, content):
        return lambda address, size: content[address - 0x1000:address - 0x1000 + size]

    def test_a_bss_object_over_zero_bytes_in_rodata_is_credited(self):
        self.assertEqual(zero_objects.zero_ranges([(0x1000, 4, '.bss')], self.retail(b'\0\0\0\0'), 0x1000, 0x2000), [(0x1000, 4)])

    def test_nonzero_retail_bytes_are_not_credited(self):
        self.assertEqual(zero_objects.zero_ranges([(0x1000, 4, '.bss')], self.retail(b'\0\0\1\0'), 0x1000, 0x2000), [])

    def test_an_object_outside_rodata_is_not_credited(self):
        self.assertEqual(zero_objects.zero_ranges([(0x3000, 4, '.bss')], self.retail(b'\0\0\0\0'), 0x1000, 0x2000), [])

    def test_a_data_object_is_not_credited_here(self):
        self.assertEqual(zero_objects.zero_ranges([(0x1000, 4, '.data')], self.retail(b'\0\0\0\0'), 0x1000, 0x2000), [])

    def test_an_empty_symbol_is_ignored(self):
        self.assertEqual(zero_objects.zero_ranges([(0x1000, 0, '.bss')], self.retail(b''), 0x1000, 0x2000), [])


class HistoryTests(unittest.TestCase):
    def run_line(self, when, arm, address, score, digest, fingerprint='now'):
        return f'{when}\t{arm}\t{address:06X}\t{score}\t{digest}\tkept/{address:06X}-{digest}.cpp\t{fingerprint}\n'

    def setUp(self):
        self.directory = tempfile.mkdtemp()
        self.saved_root = history.ROOT
        history.configure(self.directory)
        os.makedirs(os.path.join(self.directory, 'work', 'matching', 'kept'))
        os.makedirs(os.path.join(self.directory, 'data', 'matching'))
        history.current_fingerprint = lambda: 'now'

    def tearDown(self):
        import shutil
        history.configure(self.saved_root)
        status.configure(self.saved_root)
        shutil.rmtree(self.directory)

    def write_log(self, lines):
        with open(history.RUNS_LOG, 'w', encoding='utf-8') as handle:
            handle.writelines(lines)

    def write_registry(self, status_name='tried', best='9'):
        with open(history.FUNCTIONS, 'w', encoding='utf-8') as handle:
            handle.write('address\tname\tsize\tstatus\tbest\ttries\tsource\tname_source\toption_name\n' + f'0x000100\tf\t64\t{status_name}\t{best}\t1\t\t\t\n')

    def test_update_counts_each_line_once(self):
        self.write_log([self.run_line(1, 'S1-a', 0x100, 9, 'aa'), self.run_line(2, 'S1-b', 0x100, 5, 'bb')])
        self.assertEqual(history.update(), 2)
        self.assertEqual(history.update(), 0)
        with open(history.RUNS_LOG, 'a', encoding='utf-8') as handle:
            handle.write(self.run_line(3, 'S2-a', 0x100, 5, 'cc'))
        self.assertEqual(history.update(), 1)
        summary = history.summarize(0x100)
        self.assertEqual((summary['tries'], summary['arms'], summary['best'], summary['since_progress']), (3, 2, 5, 1))

    def same_runs(self, count, score=9, fingerprint='now', start=0):
        return [self.run_line(start + number, f'S{number % 3}-a', 0x100, score, f'{start + number:03x}', fingerprint) for number in range(count)]

    def test_a_function_is_exhausted_after_enough_runs_without_progress(self):
        self.write_registry()
        self.write_log(self.same_runs(105))
        history.update()
        self.assertIn('105 runs over 3 arms, registry best 9', history.exhausted(0x100))

    def test_too_few_runs_are_not_exhaustion(self):
        self.write_registry()
        self.write_log(self.same_runs(99))
        history.update()
        self.assertEqual(history.exhausted(0x100), '')

    def test_rejudging_the_best_draft_is_not_progress(self):
        self.write_registry(best='9')
        self.write_log([self.run_line(number, f'S{number % 3}-a', 0x100, 9, 'same') for number in range(105)])
        history.update()
        self.assertNotEqual(history.exhausted(0x100), '')

    def test_a_new_lowest_score_under_the_same_toolchain_is_progress(self):
        self.write_registry()
        self.write_log(self.same_runs(70) + self.same_runs(1, score=8, start=70) + self.same_runs(10, start=71))
        history.update()
        self.assertEqual(history.summarize(0x100)['since_progress'], 10)
        self.assertEqual(history.exhausted(0x100), '')

    def test_progress_after_the_wall_latched_does_not_lift_it_until_it_beats_the_registry_best(self):
        self.write_registry(best='9')
        self.write_log(self.same_runs(100))
        history.update()
        with open(history.RUNS_LOG, 'a', encoding='utf-8') as handle:
            handle.write(self.run_line(500, 'S1-a', 0x100, 9, 'again'))
        history.update()
        self.assertNotEqual(history.exhausted(0x100), '')

    def test_a_toolchain_change_does_not_lift_the_wall(self):
        self.write_registry()
        self.write_log(self.same_runs(105) + self.same_runs(3, fingerprint='newer', start=105))
        history.update()
        self.assertEqual(history.summarize(0x100)['since_progress'], 2)
        self.assertNotEqual(history.exhausted(0x100), '')

    def test_an_improved_registry_best_clears_it(self):
        self.write_registry(best='9')
        self.write_log(self.same_runs(105))
        history.update()
        self.write_registry(best='6')
        history.update()
        self.assertEqual(history.exhausted(0x100), '')
        self.assertEqual(history.summarize(0x100)['since_progress'], 0)

    def test_a_run_below_the_registry_best_clears_it_before_it_is_recorded(self):
        self.write_registry(best='9')
        self.write_log(self.same_runs(105))
        history.update()
        with open(history.RUNS_LOG, 'a', encoding='utf-8') as handle:
            handle.write(self.run_line(500, 'S1-a', 0x100, 4, 'better'))
        history.update()
        self.assertEqual(history.exhausted(0x100), '')

    def test_a_matched_function_is_never_exhausted(self):
        self.write_registry(status_name='matched', best='0')
        self.write_log(self.same_runs(130))
        history.update()
        self.assertEqual(history.exhausted(0x100), '')

    def test_a_history_best_from_another_toolchain_does_not_decide(self):
        self.write_registry(best='21')
        self.write_log([self.run_line(0, 'S0-a', 0x100, 7, 'first', 'old')] + self.same_runs(110, score=30, fingerprint='old', start=1))
        history.update()
        self.assertIn('registry best 21', history.exhausted(0x100))

    def test_replay_counts_a_matched_function_the_rule_would_have_blocked(self):
        import gzip
        self.write_registry(status_name='matched', best='0')
        status.configure(self.directory)
        os.makedirs(os.path.join(self.directory, 'config', 'us'), exist_ok=True)
        with open(os.path.join(self.directory, 'config', 'us', 'blockers.tsv'), 'w', encoding='utf-8') as handle:
            handle.write('address\tname\tsize\tkind\n')
        archive = os.path.join(self.directory, 'full.log.gz')
        with gzip.open(archive, 'wt', encoding='utf-8') as handle:
            handle.writelines(self.same_runs(110) + self.same_runs(1, score=0, start=110))
        (tries, arms, stagnant, blocked, matched, flagged, still_open), = history.replay(archive, [(100, 3, 75)])
        self.assertEqual((blocked, matched, flagged, still_open), (1, 1, 0, 0))

    def test_compaction_keeps_the_new_bests_and_the_current_runs_of_a_wave(self):
        os.makedirs(os.path.join(history.WAVES, 'W1'))
        lines = [self.run_line(1, 'S1-a', 0x100, 9, 'aa', 'old'), self.run_line(2, 'S1-a', 0x100, 9, 'ab', 'old'), self.run_line(3, 'S1-a', 0x100, 4, 'ac', 'old'),
                 self.run_line(4, 'W1-k01', 0x200, 6, 'ba'), self.run_line(5, 'W1-k01', 0x200, 8, 'bb'), self.run_line(6, 'W1-k01', 0x200, 8, 'bc', 'old')]
        self.write_log(lines)
        before, after, removed, archive = history.compact()
        self.assertEqual((before, after), (6, 4))
        self.assertTrue(os.path.exists(archive))
        kept = open(history.RUNS_LOG, encoding='utf-8').read()
        self.assertIn('\tac\t', kept)
        self.assertEqual(kept.count('W1-k01'), 2)

    def test_the_log_is_read_the_same_by_the_claim_tool_after_compaction(self):
        os.makedirs(os.path.join(history.WAVES, 'W1'))
        self.write_log([self.run_line(1, 'W1-a', 0x100, 9, 'aa'), self.run_line(2, 'W1-a', 0x100, 3, 'ab'), self.run_line(3, 'W1-a', 0x100, 5, 'ac')])
        saved = claim.RUNS_LOG, claim.fingerprint
        claim.RUNS_LOG, claim.fingerprint = history.RUNS_LOG, lambda: 'now'
        try:
            before = claim.runs('W1')
            history.compact()
            self.assertEqual(claim.runs('W1'), before)
        finally:
            claim.RUNS_LOG, claim.fingerprint = saved

    def test_update_refuses_a_log_rewritten_without_compaction(self):
        self.write_log([self.run_line(1, 'S1-a', 0x100, 9, 'aa')])
        history.update()
        self.write_log([])
        with self.assertRaises(SystemExit):
            history.update()


class ConstructorListTests(unittest.TestCase):
    def test_a_function_body_is_found_through_extern_c_and_braces(self):
        text = 'int a() { return 1; }\nextern "C" SND *func(SND *p)\n{\n    if (p) { p->vtable = D_1; }\n    return p;\n}\nint b() { return 2; }\n'
        body = constructor_list.function_body(text, 'func')
        self.assertTrue(body.startswith('extern "C" SND *func') and body.endswith('return p;\n}') and 'b()' not in body)

    def test_a_vtable_store_is_seen_in_a_body_and_a_plain_store_is_not(self):
        self.assertTrue(constructor_list.VTABLE_STORE.search('menu->vtable = &D_002D8568;'))
        self.assertTrue(constructor_list.VTABLE_STORE.search('B_003E1C80.pvtbl = D_002CA578;'))
        self.assertFalse(constructor_list.VTABLE_STORE.search('pmenu->oid = 0x52C;'))

    def test_a_mangled_constructor_is_a_class_constructor(self):
        self.assertTrue(constructor_list.CPP_CONSTRUCTOR.match('__4GIFS'))
        self.assertFalse(constructor_list.CPP_CONSTRUCTOR.match('__static_initialization_and_destruction_0'))

    def test_the_committed_table_covers_the_whole_list_and_is_current(self):
        rows = constructor_list.build()
        self.assertEqual(len(rows), 210)
        with open(constructor_list.OUTPUT, encoding='utf-8') as handle:
            self.assertEqual(handle.read(), constructor_list.render(rows))


class AliasedGlobalTests(unittest.TestCase):
    def test_a_name_gives_its_retail_address(self):
        self.assertEqual(aliased_globals.address_of('B_004425D4'), 0x4425D4)
        self.assertEqual(aliased_globals.address_of('B_FLT_002DDEE0'), 0x2DDEE0)
        self.assertEqual(aliased_globals.address_of('g_2ddf0c'), 0x2DDF0C)

    def test_a_declared_size_comes_from_the_type_a_dimension_or_the_largest_index_used(self):
        sizes = dict(aliased_globals.SCALAR_SIZES)
        self.assertEqual(aliased_globals.declared_size('int', None, None, 'B_004425D0', '', sizes), 4)
        self.assertEqual(aliased_globals.declared_size('int', None, '[8]', 'B_004425D0', '', sizes), 32)
        self.assertEqual(aliased_globals.declared_size('int', None, '[]', 'B_004425D0', 'B_004425D0[4] = 1;', sizes), 20)
        self.assertIsNone(aliased_globals.declared_size('int', None, '[]', 'B_004425D0', 'no index', sizes))
        self.assertIsNone(aliased_globals.declared_size('UNKNOWN', None, None, 'B_004425D0', '', sizes))

    def test_a_simple_local_struct_has_a_size_and_one_with_an_unknown_member_has_none(self):
        sizes = dict(aliased_globals.SCALAR_SIZES)
        aliased_globals.local_struct_sizes('struct TIDS { int startup; int render; };\nstruct BAD { MYSTERY pm; };', sizes)
        self.assertEqual(sizes.get('TIDS'), 8)
        self.assertNotIn('BAD', sizes)

    def test_the_thread_ids_are_no_longer_aliased(self):
        rows = aliased_globals.build()
        self.assertFalse([row for row in rows if row['container'] == 'B_004425D0'])
        self.assertFalse([row for row in rows if row['alias'] in ('g_2ddf0c', 'g_2dded4')])


    def test_no_world_field_is_read_as_a_separate_global_on_a_host(self):
        rows = [row for row in aliased_globals.build() if row['container'] == 'B_003DD490']
        self.assertFalse([row['alias'] for row in rows if row['alias_sources']])
        self.assertTrue([row for row in rows if row['host_macro_sources']])

    def test_every_row_names_a_source_that_reads_the_alias(self):
        for row in aliased_globals.build():
            self.assertTrue(row['alias_sources'] or row['host_macro_sources'], row['alias'])


class SuffixedGlobalTests(unittest.TestCase):
    def test_a_suffixed_name_gives_its_base_and_file_address(self):
        match = suffixed_globals.SUFFIXED.fullmatch('B_003DD490_154E10')
        self.assertEqual((match.group(1), match.group(2)), ('B_003DD490', '154E10'))
        self.assertIsNone(suffixed_globals.SUFFIXED.fullmatch('B_003DD490'))

    def test_every_suffixed_name_has_a_base_some_source_declares(self):
        for row in suffixed_globals.build():
            self.assertTrue(row['base_declared_in'], row['alias'])


class GlobalViewTests(unittest.TestCase):
    def test_the_dma_channels_and_the_mpeg_state_are_no_longer_leads(self):
        names = {row['global'] for row in scalar_pointer_globals.build()}
        self.assertFalse(names & {'g_2de594', 'g_2de598', 'B_002F66B0'})

    def test_every_lead_is_a_scalar_or_a_local_struct_with_a_real_type(self):
        for row in scalar_pointer_globals.build():
            self.assertIn(row['kind'], ('scalar', 'local'))
            self.assertTrue(row['real_type'])


class ViewHeaderTests(unittest.TestCase):
    def test_a_view_struct_and_its_class_header_are_found(self):
        import tempfile
        with tempfile.TemporaryDirectory() as folder:
            view = os.path.join(folder, 'thing.h')
            with open(view, 'w', encoding='utf-8') as handle:
                handle.write('/* struct THING in a comment */\nstruct THINGVIEW { int a; };\nstruct THING { virtual void F(); };\n')
            self.assertEqual(view_headers.view_definitions([view]), {'THINGVIEW': view})
            self.assertEqual(os.path.basename(view_headers.class_header('THING', [view])), 'thing.h')
            self.assertEqual(view_headers.class_header('OTHER', [view]), '')

    def test_the_world_view_is_used_by_one_source_only(self):
        rows = {row['view']: row for row in view_headers.build()}
        self.assertEqual(rows['SWVIEW']['sources'], 1)
        self.assertTrue(rows['SWVIEW']['paths'].endswith('QueueSwCallbackOnce.c'))

    def test_every_view_row_names_a_header_that_exists(self):
        for row in view_headers.build():
            self.assertTrue(os.path.exists(os.path.join(view_headers.ROOT, row['header'])))


class HostMenuTests(unittest.TestCase):
    """The menus' host branches built with clang on the host (tests/host/menu_slots.cpp): each menu is built through its constructor and every slot of the
    compiler's vtable runs the function retail's table holds at that index, with the object as `this`."""
    BRANCHES = {'busy': 'src/memcard-memory/memcard_memory_1accc8.cpp', 'shop': 'src/game-stepguard/ShopMenu_Construct.cpp',
                'job': 'src/game-stepguard/JobMenu_Construct.cpp', 'menu52d': 'src/game-stepguard/fun_001dd648.cpp',
                'gadget': 'src/game/GadgetMenu_Construct.cpp', 'memcard': 'src/memcard-memory/MemcardMenu_Construct.cpp',
                'title': 'src/game-stepguard/TitleMenu_Construct.cpp', 'pause': 'src/game-stepguard/StaticInitMenus.cpp'}

    @unittest.skipUnless(shutil.which('clang++'), 'needs clang++')
    def test_every_slot_of_every_host_menu_dispatches_to_its_retail_function(self):
        import subprocess
        root = os.path.dirname(HERE)
        with open(os.path.join(root, 'tests', 'host', 'menu_slots.cpp'), encoding='utf-8') as handle:
            harness = handle.read()
        for name, path in self.BRANCHES.items():
            with open(os.path.join(root, path), encoding='utf-8') as handle:
                text = handle.read()
            if name == 'pause':  # the host class of the pause menu, built inline by StaticInitMenus (no constructor function)
                start = text.index('#ifndef __mips__\nextern "C" {\nvoid PauseMenu_Update') + len('#ifndef __mips__\n')
            else:
                start = text.index('#else\n#include <new>') + len('#else\n')
            harness = harness.replace(f'//BRANCH {name}', text[start:text.index('#endif', start)])
        with tempfile.TemporaryDirectory() as folder:
            source, program = os.path.join(folder, 'menus.cpp'), os.path.join(folder, 'menus')
            with open(source, 'w', encoding='utf-8') as handle:
                handle.write(harness)
            built = subprocess.run(['clang++', '-std=gnu++98', '-w', '-I', os.path.join(root, 'include'), '-I', os.path.join(root, 'data', 'matching', 'include'),
                                    '-include', 'types.h', source, '-o', program], capture_output=True, text=True)
            self.assertEqual(built.returncode, 0, built.stderr[-1200:])
            ran = subprocess.run([program], capture_output=True, text=True)
            self.assertEqual(ran.returncode, 0, ran.stdout)
            self.assertIn('all menus dispatch', ran.stdout)


class HostLoSlotsTests(unittest.TestCase):
    """The FADE factory's host branch built with clang on the host (tests/host/lo_slots.cpp): func_00112970 builds a FADE with the compiler's vtable and every
    slot runs the function retail's table D_002CF058 holds at that index, with the object as `this` (include/lohost.h)."""

    @unittest.skipUnless(shutil.which('clang++'), 'needs clang++')
    def test_every_slot_of_the_host_fade_dispatches_to_its_retail_function(self):
        import subprocess
        root = os.path.dirname(HERE)
        with tempfile.TemporaryDirectory() as folder:
            program = os.path.join(folder, 'lo_slots')
            built = subprocess.run(['clang++', '-std=gnu++98', '-w', '-I', os.path.join(root, 'include'), '-I', os.path.join(root, 'data', 'matching', 'include'),
                                    '-include', 'types.h', os.path.join(root, 'tests', 'host', 'lo_slots.cpp'), '-o', program], capture_output=True, text=True)
            self.assertEqual(built.returncode, 0, built.stderr[-1200:])
            ran = subprocess.run([program], capture_output=True, text=True)
            self.assertEqual(ran.returncode, 0, ran.stdout)
            self.assertIn('fade dispatches all 48 slots', ran.stdout)


class StatusTests(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.mkdtemp()
        self.saved_root = status.ROOT
        status.configure(self.directory)
        os.makedirs(os.path.join(self.directory, 'config', 'matching'))
        os.makedirs(os.path.join(self.directory, 'config', 'us'))

    def tearDown(self):
        import shutil
        status.configure(self.saved_root)
        shutil.rmtree(self.directory)

    def write(self, name, text):
        with open(os.path.join(self.directory, name), 'w', encoding='utf-8') as handle:
            handle.write(text)

    def registry(self, *rows):
        self.write('config/matching/function_status.tsv', '\t'.join(status.FIELDS) + '\n' + ''.join('\t'.join(row) + '\n' for row in rows))

    def row(self, address, kind='soft', cls='tie', reviewed='', unlock='a lever'):
        return (address, 'name', kind, cls, 'why', 'proof', unlock, reviewed, '', '')

    def test_a_soft_row_is_due_only_for_a_measured_lever_of_its_class_newer_than_its_review(self):
        self.write('config/matching/levers.tsv', '\t'.join(status.LEVER_FIELDS) + '\na\t2026-11-20\ttie\tf\te\tyes\nb\t2026-11-20\tbogus\tf\te\tyes\nc\t2026-11-20\ttie\tf\te\tno\nd\t2026-10-01\ttie\tf\te\tyes\n')
        row = dict(zip(status.FIELDS, self.row('0x100', reviewed='2026-11-01')))
        self.assertEqual(status.due(row), ['a'])
        self.assertEqual(status.due(dict(row, reviewed='')), ['a', 'd'])
        self.assertEqual(status.due(dict(row, kind='hard')), [])

    def test_the_permanent_blockers_are_read_from_the_derived_table(self):
        self.registry()
        self.write('config/us/blockers.tsv', 'address\tname\tsize\tkind\n0X100\tf\t8\tvu\n')
        why = status.blocked(0x100)
        self.assertEqual((why['kind'], why['class'], why['source']), ('hard', 'vu', 'blockers.tsv'))
        self.assertIsNone(status.blocked(0x200))

    def test_the_check_reports_a_hard_row_the_blockers_table_already_has(self):
        self.registry(self.row('0x100', kind='hard', cls='fragment'))
        self.write('config/us/blockers.tsv', 'address\tname\tsize\tkind\n0X100\tf\t8\tvu\n')
        self.assertTrue(any('already in config/us/blockers.tsv' in message for message in status.problems()))

    def test_the_check_finds_a_row_for_a_function_the_local_registry_holds_as_matched(self):
        self.registry(self.row('0x100'), self.row('0x200'))
        self.assertEqual(status.problems(), [])
        os.makedirs(os.path.join(self.directory, 'data', 'matching'))
        self.write('data/matching/functions.tsv', 'address\tname\tsize\tstatus\tbest\ttries\tsource\tname_source\toption_name\n0x000100\tf\t8\tmatched\t0\t1\t\t\t\n')
        self.assertEqual(status.problems(), ['0x000100: matched in the registry, delete its row'])

    def test_open_lists_the_drafts_of_the_registry_best_first(self):
        self.write('config/matching/function_registry.tsv', 'address\tname\tsize\tstate\tfile\tscore\tblocker\tinline\twall\tpal\n'
                   '0x000100\tb\t8\tdraft\tx\t9\t\t\t\t\n0x000200\ta\t8\tdraft\tx\t2\t\t\t\t\n0x000300\tc\t8\twall\tx\t1\t\t\tsoft/tie\t\n')
        self.assertEqual([(score, name) for score, _, name, _, _ in status.open_work()], [(2, 'a'), (9, 'b')])
        self.assertEqual(len(status.open_work(5)), 1)

    def test_the_check_wants_an_unlock_on_a_soft_row_and_a_known_kind(self):
        self.registry(self.row('0x100', unlock=''), self.row('0x200', kind='weird'))
        messages = ' '.join(status.problems())
        self.assertIn('says what would unlock it', messages)
        self.assertIn("kind 'weird'", messages)


if __name__ == '__main__':
    unittest.main()


class FunctionRegistryTests(unittest.TestCase):
    def sources(self, **tables):
        names = ('matched', 'draft', 'blocker', 'inline', 'wall', 'pal', 'local', 'history')
        return {name: tables.get(name, {}) for name in names}

    def test_a_function_matched_and_still_a_draft_is_flagged(self):
        row = {'name': 'Foo', 'size': '8', 'file': 'a/Foo.cpp', 'score': '3'}
        sources = self.sources(matched={0x100000: row}, draft={0x100000: row}, pal={0x100000: {'name': 'Foo', 'pair': 'same'}})
        found, _ = function_registry.problems(sources, function_registry.derive(sources))
        self.assertTrue(any('still a draft' in line for line in found))

    def test_a_hard_row_counts_as_a_blocker_without_a_blockers_row(self):
        wall = {'name': 'Foo', 'kind': 'hard', 'class': 'fragment'}
        sources = self.sources(wall={0x100000: wall})
        self.assertEqual(function_registry.derive(sources)[0x100000]['state'], 'blocker')

    def test_a_mangled_and_a_plain_name_agree(self):
        self.assertEqual(function_registry.unmangled('Foo__FP2JT'), function_registry.unmangled('Foo'))


class TablesTests(unittest.TestCase):
    def write(self, directory, name, text):
        path = os.path.join(directory, name)
        with open(path, 'w', encoding='utf-8') as handle:
            handle.write(text)
        return path

    def test_an_absent_table_reads_as_no_rows(self):
        self.assertEqual(tables.read_tsv('/nonexistent/table.tsv'), [])

    def test_a_table_reads_as_dicts_by_header(self):
        with tempfile.TemporaryDirectory() as directory:
            path = self.write(directory, 'a.tsv', 'address\tname\n0X100\tFoo\n')
            self.assertEqual(tables.read_tsv(path), [{'address': '0X100', 'name': 'Foo'}])

    def test_a_symbol_line_gives_name_address_and_comment(self):
        with tempfile.TemporaryDirectory() as directory:
            path = self.write(directory, 's.txt', 'Foo__FP2JT = 0x001191E8; // type:func size:0x11C\n')
            self.assertEqual(list(tables.symbol_entries(path)), [('Foo__FP2JT', 0x1191E8, ' // type:func size:0x11C')])

    def test_comment_and_blank_lines_are_not_symbols(self):
        with tempfile.TemporaryDirectory() as directory:
            path = self.write(directory, 's.txt', '// Generated = 0x1;\n\nBar=0x20;\n')
            self.assertEqual([name for name, _, _ in tables.symbol_entries(path)], ['Bar'])

    def test_an_absent_symbol_file_is_an_error(self):
        with self.assertRaises(FileNotFoundError):
            list(tables.symbol_entries('/nonexistent/symbol_addrs.txt'))

    def test_a_comment_attribute_is_found_by_key(self):
        self.assertEqual(tables.symbol_attribute(' // type:func size:0x11C', 'size'), '0x11C')

    def test_a_missing_attribute_is_none(self):
        self.assertIsNone(tables.symbol_attribute(' // type:func', 'size'))

    def test_an_unknown_manifest_is_refused(self):
        with self.assertRaises(ValueError):
            tables.manifest('include')
