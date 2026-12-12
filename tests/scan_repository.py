#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Regression tests of the tables built from the whole repository (slow: each reads every source). Run them all with `make test`, all but the repository scans with `make test-fast`."""
import os
import unittest

import support  # noqa: F401  (puts scripts/ on sys.path)
import view_headers  # noqa: E402
import aliased_globals  # noqa: E402


class AliasedGlobalScanTests(unittest.TestCase):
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


class ViewHeaderScanTests(unittest.TestCase):
    def test_the_world_view_is_used_by_one_source_only(self):
        rows = {row['view']: row for row in view_headers.build()}
        self.assertEqual(rows['SWVIEW']['sources'], 1)
        self.assertTrue(rows['SWVIEW']['paths'].endswith('QueueSwCallbackOnce.c'))

    def test_every_view_row_names_a_header_that_exists(self):
        for row in view_headers.build():
            self.assertTrue(os.path.exists(os.path.join(view_headers.ROOT, row['header'])))


if __name__ == '__main__':
    unittest.main()
