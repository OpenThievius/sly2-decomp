#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Regression tests of the reports: blockers, progress, PAL, the port tables (aliases, globals, view headers, host menus). Run them all with `make test`, all but the repository scans with `make test-fast`."""
import json
import os
import shutil
import struct
import tempfile
import unittest

import support  # puts scripts/ on sys.path
import blockers_report  # noqa: E402
import classify_blockers  # noqa: E402
import call_graph  # noqa: E402
import pointer_tables  # noqa: E402
import layers  # noqa: E402
import check_host_syntax  # noqa: E402
import compile_unit  # noqa: E402
import status  # noqa: E402
import constructor_list  # noqa: E402
import view_headers  # noqa: E402
import aliased_globals  # noqa: E402
import suffixed_globals  # noqa: E402
import scalar_pointer_globals  # noqa: E402
import progress  # noqa: E402
import pair_versions  # noqa: E402
import version_check  # noqa: E402
import pal_report  # noqa: E402
import disc_extract  # noqa: E402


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
        root = os.path.dirname(support.SCRIPTS)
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
        root = os.path.dirname(support.SCRIPTS)
        with tempfile.TemporaryDirectory() as folder:
            program = os.path.join(folder, 'lo_slots')
            built = subprocess.run(['clang++', '-std=gnu++98', '-w', '-I', os.path.join(root, 'include'), '-I', os.path.join(root, 'data', 'matching', 'include'),
                                    '-include', 'types.h', os.path.join(root, 'tests', 'host', 'lo_slots.cpp'), '-o', program], capture_output=True, text=True)
            self.assertEqual(built.returncode, 0, built.stderr[-1200:])
            ran = subprocess.run([program], capture_output=True, text=True)
            self.assertEqual(ran.returncode, 0, ran.stdout)
            self.assertIn('fade dispatches all 48 slots', ran.stdout)


if __name__ == '__main__':
    unittest.main()
