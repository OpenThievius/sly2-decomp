# SPDX-License-Identifier: GPL-3.0-or-later
"""version_check.py: functions whose PAL code differs in size from US."""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'scripts'))
import version_check  # noqa: E402

ADD, JUMP, STORE, LOAD = 0x00431021, 0x03E00008, 0xAFBF0000, 0x8FBF0000


class VersionCheckTest(unittest.TestCase):
    def test_an_inserted_instruction_does_not_shift_the_later_pairs(self):
        self.assertEqual(version_check.us_indices([STORE, LOAD, JUMP], [STORE, ADD, LOAD, JUMP]), {0: 0, 2: 1, 3: 2})

    def test_a_whole_file_function_is_found_by_name_when_it_moved(self):
        self.assertEqual(version_check.whole_symbol({0: 'first', 24: 'second'}, 'second', 16), 'second')

    def test_a_compiler_named_function_is_found_at_its_offset(self):
        self.assertEqual(version_check.whole_symbol({16: '_GLOBAL_$I$x'}, 'StaticInit', 16), '_GLOBAL_$I$x')


if __name__ == '__main__':
    unittest.main()
