# SPDX-License-Identifier: GPL-3.0-or-later
"""version_check.py: functions whose PAL code differs in size from US."""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'scripts'))
import pair_versions  # noqa: E402
import version_check  # noqa: E402


class VersionCheckTest(unittest.TestCase):
    def wrong(self, other_address, holds=True):
        site = version_check.Site
        us_sites = [site('call', 'callee', 0, 0x100000, True)]
        other_sites = [site('call', 'callee', 0, other_address, holds)]
        return version_check.wrong_sites(us_sites, other_sites, {}, {0x100000: 0x100040}, {}, {})

    def test_a_call_to_the_paired_function_is_right(self):
        self.assertEqual(self.wrong(0x100040), [])

    def test_a_call_to_another_function_is_wrong(self):
        self.assertEqual([expected for _, expected in self.wrong(0x100080)], [0x100040])

    def test_object_rodata_that_the_other_version_does_not_hold_is_wrong(self):
        local = version_check.Site('local', '.rodata', 0, 0x200000, False)
        self.assertEqual(version_check.wrong_sites([], [local], {}, {}, {}, {}), [(local, None)])

    def test_a_function_that_moved_is_found_by_its_us_symbol(self):
        self.assertEqual(version_check.object_symbol({0: 'first', 24: 'second'}, {0: 'first', 16: 'second'}, 16), 'second')

    def test_a_function_the_other_version_does_not_build_has_no_symbol(self):
        self.assertIsNone(version_check.object_symbol({0: 'first'}, {0: 'first', 16: 'second'}, 16))

    def test_a_static_initialiser_is_found_under_its_other_name(self):
        self.assertEqual(version_check.object_symbol({8: '_GLOBAL_$I$pal'}, {0: '_GLOBAL_$I$us'}, 0), '_GLOBAL_$I$pal')

    def test_a_function_that_grew_is_paired_by_alignment(self):
        self.assertEqual(pair_versions.align_gap([1, 2, 3, 4], [9, 1, 2, 7, 3, 4], [(0, 4)]), {0: 1})


if __name__ == '__main__':
    unittest.main()
