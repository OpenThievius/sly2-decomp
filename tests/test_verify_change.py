# SPDX-License-Identifier: GPL-3.0-or-later
"""verify_change.py and version_check.py: the decisions that need no compiler."""
import types
import os
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'scripts'))
import version_check  # noqa: E402
import verify_change as verify  # noqa: E402

PLAIN = {'__LINE__'}  # what position_macros() gives without macros of its own


def same(old, new):
    return verify.logical_lines(old, PLAIN) == verify.logical_lines(new, PLAIN)


def write(root, path, text):
    full = os.path.join(root, path)
    os.makedirs(os.path.dirname(full), exist_ok=True)
    with open(full, 'w', encoding='utf-8') as handle:
        handle.write(text)


def digest(*sites, text='11111111', defined=()):
    """An object digest whose sites are (offset, symbol name)."""
    return {'sections': {'.text': [4, 8, text]}, 'text': {'.text': text}, 'defined': list(defined),
            'relocations': [['.text', offset, 4, ['extern', name]] for offset, name in sites]}


class LexicalFilterTest(unittest.TestCase):
    def test_a_comment_and_spacing_are_nothing(self):
        self.assertTrue(same('int a;\nint b;\n', '// new\nint   a; /* more\nlines */\nint b;\n'))

    def test_a_changed_constant_is_seen(self):
        self.assertFalse(same('#define FRAMES 60\n', '#define FRAMES 61\n'))

    def test_a_space_that_splits_an_operator_is_seen(self):
        self.assertFalse(same('x = a++b;\n', 'x = a+ +b;\n'))

    def test_a_function_like_macro_differs_from_an_object_like_one(self):
        self.assertFalse(same('#define f(x) x\n', '#define f (x) x\n'))

    def test_a_comment_marker_in_a_string_is_text(self):
        self.assertFalse(same('char *s = "// one";\n', 'char *s = "// two";\n'))

    def test_asm_with_operands_keeps_its_line(self):
        self.assertFalse(same('asm("x" : "=r"(a));\n', '\nasm("x" : "=r"(a));\n'))

    def test_an_asm_label_keeps_no_line(self):
        self.assertTrue(same('void f() __asm__("g");\n', '\nvoid f() __asm__("g");\n'))

    def test_preprocessed_text_ignores_line_markers(self):
        self.assertEqual(verify.normalised_preprocessed('# 1 "a.h"\nint a;\n'), verify.normalised_preprocessed('# 9 "a.h"\n\nint a;\n'))


class LiteralTest(unittest.TestCase):
    def test_spacing_in_a_literal_over_several_lines_is_seen(self):
        self.assertFalse(same('char *s = "one\n    two";\n', 'char *s = "one\n  two";\n'))

    def test_spacing_in_a_preprocessed_literal_over_several_lines_is_seen(self):
        self.assertNotEqual(verify.normalised_preprocessed('char *s = "a\n  b  c";\n'), verify.normalised_preprocessed('char *s = "a\n  b c";\n'))


class SplitCallTest(unittest.TestCase):
    def positions_differ(self, old, new):
        return verify.logical_lines(old, {'LOG'}) != verify.logical_lines(new, {'LOG'})

    def test_a_moved_closing_parenthesis_of_a_position_macro_is_seen(self):
        self.assertTrue(self.positions_differ('LOG(a,\n b\n);\n', 'LOG(a,\n b);\n\n'))

    def test_a_call_moved_below_its_name_is_seen(self):
        self.assertTrue(self.positions_differ('LOG\n(a);\n', 'LOG\n\n(a);\n'))

    def test_a_macro_passed_to_another_call_is_seen(self):
        self.assertTrue(self.positions_differ('APPLY(LOG,\n a);\n', 'APPLY(LOG,\n\n a);\n'))

    def test_a_statement_without_the_macro_keeps_no_line(self):
        self.assertFalse(self.positions_differ('LOG(a);\nint b;\n', 'LOG(a);\n\nint b;\n'))


class IncludeTest(unittest.TestCase):
    def test_a_comment_opener_inside_a_line_comment_hides_no_include(self):
        with tempfile.TemporaryDirectory() as root:
            write(root, 'a.cpp', '// shared layouts: include/*.h\n#include "one.h"\n/* end */\n')
            write(root, 'include/one.h', 'int one;\n')
            version_check._includes.clear()
            found = version_check.direct_includes(os.path.join(root, 'a.cpp'), os.path.join(root, 'include'))[0]
            self.assertEqual((verify.Tree(root).includes('a.cpp')[0], len(found)), (['include/one.h'], 1))


class UnitTest(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory()
        root = self.directory.name
        write(root, 'src/MANIFEST.tsv', 'address\tname\tsize\tfile\twhole_file\n0X100\tf\t8\ta/f.cpp\t\n0X200\tg\t8\ta/w.cpp\ta/w.cpp\n')
        write(root, 'config/us/whole_files.tsv', 'start\tend\tfile\n0X200\t0X300\ta/w.cpp\n')
        write(root, 'config/us/vu0_regs.txt', '0x100\n')
        write(root, 'src/a/f.cpp', '#include "one.h"\n')
        write(root, 'include/one.h', '#include "two.h"\n')
        write(root, 'include/two.h', 'int two;\n')
        self.tree = verify.Tree(root)

    def tearDown(self):
        self.directory.cleanup()

    def test_a_function_inside_a_whole_file_is_not_a_unit(self):
        self.assertEqual(sorted(verify.units_of(self.tree)), [('function', 0x100), ('whole', 0x200)])

    def test_a_listed_function_takes_its_option(self):
        self.assertTrue(verify.units_of(self.tree)['function', 0x100]['vu0'])

    def test_the_closure_follows_headers(self):
        self.assertEqual(self.tree.closure('src/a/f.cpp'), (['include/one.h', 'include/two.h', 'src/a/f.cpp'], False))

    def test_build_tooling_is_not_provable(self):
        paths = ['scripts/build/link_image.py', 'Makefile', 'pyproject.toml', 'uv.lock', 'requirements-dev.txt']
        self.assertEqual([path for path in paths if not verify.TOOLING.match(path)], [])


class SymbolTest(unittest.TestCase):
    KEY = ('function', 0x100)

    def newly(self, before, after, old_undefined, new_undefined):
        return set(verify.newly_undefined({self.KEY: digest(*before)}, {self.KEY: digest(*after)}, old_undefined, new_undefined))

    def test_a_defined_name_renamed_to_an_undefined_one_is_new(self):
        self.assertEqual(self.newly([(0, 'known')], [(0, 'nowhere')], set(), {'nowhere'}), {'nowhere'})

    def test_an_undefined_name_that_is_only_renamed_is_not_new(self):
        self.assertEqual(self.newly([(0, 'func_1_171D58')], [(0, 'FindStepGoal_171D58')], {'func_1_171D58'}, {'FindStepGoal_171D58'}), set())

    def test_one_site_that_was_defined_makes_the_name_new(self):
        self.assertEqual(self.newly([(0, 'old'), (4, 'known')], [(0, 'name'), (4, 'name')], {'old'}, {'name'}), {'name'})

    def test_a_renamed_site_is_reported_apart_from_the_structure(self):
        old, new = digest((0, 'a')), digest((0, 'b'))
        self.assertEqual((verify.difference(old, new), verify.renames(old, new)), (None, [('.text', 0, 4, ['extern', 'a'], ['extern', 'b'])]))

    def test_changed_code_is_a_difference(self):
        self.assertIn('.text', verify.difference(digest(), digest(text='22222222')))

    def test_an_address_name_resolves_to_its_address(self):
        self.assertEqual(verify.resolve('B_002DD300', {}), 0x2DD300)


class MovedSymbolTest(unittest.TestCase):
    def test_two_definitions_that_exchange_names_are_a_difference(self):
        old = digest(defined=[['one', '.text', 0, 4, 1], ['two', '.text', 8, 4, 1]])
        new = digest(defined=[['one', '.text', 8, 4, 1], ['two', '.text', 0, 4, 1]])
        self.assertIn('moved', verify.difference(old, new))

    def test_a_site_that_points_elsewhere_in_its_object_is_a_difference(self):
        old, new = digest(), digest()
        old['relocations'], new['relocations'] = [['.text', 0, 4, ['defined', '.text', 0, 'one']]], [['.text', 0, 4, ['defined', '.text', 8, 'two']]]
        self.assertIn('elsewhere', verify.difference(old, new))

    def test_a_name_that_two_units_exchange_is_reported(self):
        def unit(name):
            return digest(defined=[[name, '.text', 0, 4, 1]])
        old, new = {('function', 1): unit('a'), ('function', 2): unit('b')}, {('function', 1): unit('b'), ('function', 2): unit('a')}
        self.assertEqual(verify.moved_definitions(old, new), ['a', 'b'])


class OutsideGitTest(unittest.TestCase):
    def lab(self, root, body):
        write(root, 'data/matching/functions.tsv', 'address\tname\tsize\tsource\tstatus\ttries\n0X100\tf\t8\tdata/matching/src/fn/f.cpp\tmatched\t1\n')
        write(root, 'data/matching/src/fn/f.cpp', '#include "one.h"\nint f() { return %s; }\n' % body)
        write(root, 'data/matching/include/one.h', 'int one;\n')
        return {'toolchain': 'same', 'dependencies': {}, 'lab': verify.lab_digests(root)}

    def test_an_edited_lab_copy_is_refused(self):
        with tempfile.TemporaryDirectory() as root:
            recorded = self.lab(root, '0')
            self.assertIn('data/matching/src/fn/f.cpp', verify.outside_git_differences(recorded, self.lab(root, '2'))[0])

    def test_an_unchanged_lab_is_accepted(self):
        with tempfile.TemporaryDirectory() as root:
            self.assertEqual(verify.outside_git_differences(self.lab(root, '0'), self.lab(root, '0')), [])

    def test_no_record_is_refused(self):
        self.assertTrue(verify.outside_git_differences(None, {}))


class HostCandidateTests(unittest.TestCase):
    def test_a_unit_whose_retail_output_is_unchanged_is_still_host_checked(self):
        tree = types.SimpleNamespace(read=lambda path: b'x')
        units = {'one': {'path': 'src/one.cpp'}}
        self.assertEqual(verify.host_candidates(['one'], units, {'include/two.h'}, tree), ['include/two.h', 'src/one.cpp'])


class HostErrorTest(unittest.TestCase):
    def test_an_error_the_change_brought_is_reported(self):
        self.assertIn('new.c', verify.host_gained('new.c', 'old.c', 'bad', lambda path: ''))

    def test_an_error_the_file_had_under_its_old_name_is_not(self):
        self.assertIsNone(verify.host_gained('new.c', 'old.c', 'bad', {'old.c': 'bad'}.get))

    def test_a_new_file_with_an_error_is_reported(self):
        self.assertIsNotNone(verify.host_gained('new.c', 'new.c', 'bad', lambda path: None))

    def test_a_renamed_unit_is_compared_with_its_old_path(self):
        old, new = {('function', 1): {'path': 'src/fun.c'}}, {('function', 1): {'path': 'src/Named.c'}}
        self.assertEqual(verify.baseline_paths(old, new, {}), {'src/Named.c': 'src/fun.c'})


class VersionCacheTest(unittest.TestCase):
    def test_the_source_digest_follows_the_contents_of_what_it_includes(self):
        with tempfile.TemporaryDirectory() as root:
            write(root, 'a.cpp', '#include "one.h"\n')
            write(root, 'include/one.h', 'int one;\n')
            write(root, 'include/other.h', 'int other;\n')

            def digest_of_source():
                version_check._digests.clear()
                version_check._includes.clear()
                return version_check.sources_digest(os.path.join(root, 'a.cpp'), os.path.join(root, 'include'))

            first = digest_of_source()
            write(root, 'include/other.h', 'int changed;\n')
            unrelated = digest_of_source()
            write(root, 'include/one.h', 'int two;\n')
            self.assertEqual((unrelated == first, digest_of_source() == first), (True, False))

    def test_the_key_of_a_whole_file_function_follows_include(self):
        row = {'address': '0X100', 'name': 'f', 'size': '8', 'source': ''}
        with tempfile.TemporaryDirectory() as root:
            write(root, 'src/a/w.cpp', '#include "one.h"\n')

            def key(body):
                write(root, 'include/one.h', body)
                version_check._digests.clear()
                version_check._includes.clear()
                return version_check.row_key('context', row, 0x100, os.path.join(root, 'other.elf'), ('a/w.cpp', 0x100))

            with mock.patch.object(version_check, 'LAB', root):
                self.assertNotEqual(key('int one;\n'), key('int two;\n'))


if __name__ == '__main__':
    unittest.main()
