#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Regression tests of the build: assembly units, whole files, compile_unit, export_src and export_nonmatching, the data and rodata tools. Run them all with `make test`, all but the repository scans with `make test-fast`."""
import json
import os
import re
import struct
import tempfile
import unittest
import unittest.mock

import support  # puts scripts/ on sys.path
import asm_units  # noqa: E402
import layers  # noqa: E402
import check_unit  # noqa: E402
import compile_unit  # noqa: E402
import delay_slots  # noqa: E402
import original_data  # noqa: E402
import zero_objects  # noqa: E402
import export_nonmatching  # noqa: E402
import make_whole_files  # noqa: E402
import object_files  # noqa: E402
import export_src  # noqa: E402
import prologue_profile  # noqa: E402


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
    ROOT = os.path.join(support.SCRIPTS, '..')

    def setUp(self):
        import csv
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


class MovablesFlagTests(unittest.TestCase):
    def test_a_listed_function_is_compiled_with_the_flag(self):
        self.assertTrue(compile_unit.movables_for(0x20C0E8))

    def test_an_unlisted_function_is_not(self):
        self.assertFalse(compile_unit.movables_for(0x100000))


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


class PrologueProfileTests(unittest.TestCase):
    def test_frame_with_ra_saved_first(self):
        words = [0x27BDFFE0, 0xFFBF0010, 0xFFB00000]  # addiu sp,sp,-32; sd ra,16(sp); sd s0,0(sp)
        self.assertEqual(prologue_profile.classify(words), 'sd stride 16, ra first')

    def test_quadword_save_is_a_different_class(self):
        words = [0x27BDFFC0, 0x7FB10010, 0xFFBF0000, 0x7FB00020]  # sq s1; sd ra; sq s0
        self.assertTrue(prologue_profile.classify(words).startswith('sdsq'))

    def test_function_without_frame_has_no_class(self):
        self.assertIsNone(prologue_profile.classify([0x03E00008, 0x00000000]))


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
        rows = original_data.read(os.path.join(os.path.dirname(support.SCRIPTS), 'config', 'us', 'original_data.tsv'))
        self.assertEqual({row['name'] for row in rows} >= {'vutext', 'irx'}, True)
        self.assertTrue(all(row['size'] > 0 and row['address'] > 0 for row in rows))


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

    def test_a_volatile_store_before_a_conditional_branch_moves_into_its_slot(self):
        filled = delay_slots.fill('x:\n' + self.VOLATILE_STORE + '\tbeqz\t$2,.L1\n')
        self.assertIn('\t.set\tnoreorder\n\tbeqz\t$2,.L1\n\tsw\t$0,0($3)\n\t.set\treorder', filled)

    def test_a_volatile_store_before_a_branch_likely_stays(self):
        text = 'x:\n' + self.VOLATILE_STORE + '\tbeql\t$2,$3,.L1\n'
        self.assertEqual(delay_slots.fill(text), text)

    def test_a_store_of_the_return_address_stays(self):
        text = 'x:\n' + self.VOLATILE_STORE.replace('$0,0($3)', '$31,0($3)') + '\tjal\tInitIpu\n'
        self.assertEqual(delay_slots.fill(text), text)

    def test_a_store_to_a_constant_keeps_the_assemblers_lui_before_the_call(self):
        filled = delay_slots.fill('x:\n\t#.set\tvolatile\n\tsw\t$3,0x1000b000\n\t#.set\tnovolatile\n\tjal\tf\n')
        self.assertIn('\tlui\t$1,4097\n\tjal\tf\n\tsw\t$3,-20480($1)', filled)

    VOLATILE_LOAD = '\t#.set\tvolatile\n\tlw\t$4,%lo(D_002C6768)($2)\n\t#.set\tnovolatile\n'
    NOREORDER_NOP = '\t.set\tnoreorder\n\tnop\n\t.set\treorder\n'

    def test_a_volatile_load_before_a_call_moves_into_its_slot(self):
        filled = delay_slots.fill('x:\n\tsw\t$0,0($3)\n' + self.VOLATILE_LOAD + '\tjal\tSignalSema\n')
        self.assertIn('\t.set\tnoreorder\n\tjal\tSignalSema\n\tlw\t$4,%lo(D_002C6768)($2)\n\t.set\treorder', filled)

    def test_a_volatile_load_from_a_bare_symbol_stays(self):
        text = 'x:\n' + self.VOLATILE_LOAD.replace('%lo(D_002C6768)($2)', 'D_002C6768') + '\tjal\tSignalSema\n'
        self.assertEqual(delay_slots.fill(text), text)

    def test_a_volatile_load_before_a_return_stays(self):
        text = 'x:\n' + self.VOLATILE_LOAD + '\tj\t$31\n'
        self.assertEqual(delay_slots.fill(text), text)

    def test_a_volatile_load_before_a_conditional_branch_stays(self):
        text = 'x:\n' + self.VOLATILE_LOAD + '\tbeqz\t$2,.L1\n'
        self.assertEqual(delay_slots.fill(text), text)

    def test_a_volatile_load_after_a_noreorder_instruction_stays(self):
        text = self.NOREORDER_NOP + self.VOLATILE_LOAD + '\tjal\tSignalSema\n'
        self.assertEqual(delay_slots.fill(text), text)

    def test_a_label_after_a_noreorder_instruction_does_not_free_the_load(self):
        text = self.NOREORDER_NOP + '$L3:\n' + self.VOLATILE_LOAD + '\tjal\tSignalSema\n'
        self.assertEqual(delay_slots.fill(text), text)

    def test_a_directive_after_a_noreorder_instruction_does_not_free_the_load(self):
        text = self.NOREORDER_NOP + '\t.p2align 2\n$L3:\n' + self.VOLATILE_LOAD + '\tjal\tSignalSema\n'
        self.assertEqual(delay_slots.fill(text), text)

    def test_a_volatile_store_after_a_noreorder_instruction_stays(self):
        text = self.NOREORDER_NOP + self.VOLATILE_STORE + '\tjal\tInitIpu\n'
        self.assertEqual(delay_slots.fill(text), text)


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



class ObjectFilesTests(unittest.TestCase):
    def test_an_objects_statements_stay_in_one_link_run(self):
        statements = [('a.text', 'a.o'), ('b.text', 'b.o'), ('a.rodata', 'a.o'), ('c.text', 'c.o')]
        chunks = object_files.chunk_groups(statements, 2)
        run_of = {statements[index][1]: number for number, chunk in enumerate(chunks) for index in chunk if statements[index][1] == 'a.o'}
        self.assertEqual(len(set(run_of.values())), 1)

    def test_every_statement_lands_in_exactly_one_run(self):
        statements = [(f'{index}.text', f'{index % 3}.o') for index in range(10)]
        chunks = object_files.chunk_groups(statements, 4)
        self.assertEqual(sorted(index for chunk in chunks for index in chunk), list(range(10)))

    def test_no_run_is_empty(self):
        self.assertEqual(object_files.chunk_groups([('a', 'a.o')], 4), [[0]])

    def test_an_address_name_is_recognised(self):
        self.assertTrue(object_files.ADDRESS_NAME.match('B_002DD548'))


class AssemblerChoiceTests(unittest.TestCase):
    def test_a_windows_assembler_runs_under_wibo(self):
        with unittest.mock.patch.object(compile_unit, 'EE_AS', '/tools/ps2eeas/Ps2EeAs-loop5.exe'):
            self.assertEqual(compile_unit.assembler_command(), [compile_unit.WIBO, '/tools/ps2eeas/Ps2EeAs-loop5.exe'])

    def test_a_native_assembler_runs_as_it_is(self):
        with unittest.mock.patch.object(compile_unit, 'EE_AS', '/tools/ps2eeas/ps2eeas'):
            self.assertEqual(compile_unit.assembler_command(), ['/tools/ps2eeas/ps2eeas'])

    def test_the_environment_names_the_assembler_first(self):
        with unittest.mock.patch.dict(os.environ, {'EE_AS_EXE': '/somewhere/candidate'}):
            self.assertEqual(compile_unit.chosen_assembler(), '/somewhere/candidate')

    def test_wibo_in_the_environment_keeps_the_windows_assembler(self):
        with unittest.mock.patch.dict(os.environ, {'EE_AS_WIBO': '1'}), unittest.mock.patch.dict(os.environ, {}, clear=False):
            os.environ.pop('EE_AS_EXE', None)
            self.assertEqual(compile_unit.chosen_assembler(), compile_unit.EE_AS_BUILD)


if __name__ == '__main__':
    unittest.main()
