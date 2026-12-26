# SPDX-License-Identifier: GPL-3.0-or-later
"""pal_diff.py: word alignment of two data sections and the status of a symbol."""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'scripts'))
import pal_diff  # noqa: E402

P = pal_diff.POINTER


def status(us, other, us_normal, other_normal):
    mapping, _ = pal_diff.align(us_normal, other_normal)
    return pal_diff.classify(range(len(us)), mapping, us, other, us_normal, other_normal)[0]


class PalDiffTest(unittest.TestCase):
    def test_same_words_are_identical(self):
        self.assertEqual(status([1, 2], [1, 2], [1, 2], [1, 2]), 'identical')

    def test_moved_address_is_relocated(self):
        self.assertEqual(status([1, 0x100000], [1, 0x100010], [1, P], [1, P]), 'relocated')

    def test_other_value_is_changed(self):
        self.assertEqual(status([1, 2, 3], [1, 9, 3], [1, 2, 3], [1, 9, 3]), 'changed')

    def test_address_pointing_elsewhere_is_retargeted(self):
        mapping = {0: 0}
        self.assertEqual(pal_diff.classify(range(1), mapping, [0x100000], [0x100010], [P], [P], {0x100000: 0x100020}.get)[0], 'retargeted')

    def test_words_inserted_inside_a_symbol_change_it(self):
        self.assertEqual(status([1, 2], [1, 7, 2], [1, 2], [1, 7, 2]), 'changed')

    def test_inserted_words_are_reported_as_added(self):
        self.assertEqual(pal_diff.align([1, 2], [1, 7, 8, 2])[1], [(1, 3)])


if __name__ == '__main__':
    unittest.main()
