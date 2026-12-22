#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Regression tests of the function records: record, claim, park, history, status, the registry and its tables, list_functions. Run them all with `make test`, all but the repository scans with `make test-fast`."""
import json
import os
import re
import shutil
import tempfile
import unittest

import support  # puts scripts/ on sys.path
import function_registry  # noqa: E402
import tables  # noqa: E402
import claim  # noqa: E402
import classify_blockers  # noqa: E402
import check_unit  # noqa: E402
import list_functions  # noqa: E402
import history  # noqa: E402
import status  # noqa: E402
import park  # noqa: E402
import record  # noqa: E402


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

    def test_a_register_pin_marked_steered_is_allowed(self):
        source = 'void f(void) { register int n asm("$5"); }  // steered: keeps n in $a1; honest best 6\n'
        self.assertEqual(record.scan(source), [])

    def test_an_empty_asm_barrier_marked_steered_is_allowed(self):
        source = 'void f(void) {\n    g();\n    asm volatile("");  // steered: holds the store below the call; honest best 4\n}\n'
        self.assertEqual(record.scan(source), [])

    def test_an_empty_asm_barrier_without_the_marker_is_flagged(self):
        found = record.scan('void f(void) {\n    g();\n    asm volatile("");\n}\n')
        self.assertEqual([what for _, what, _ in found], ['inline asm'])

    def test_a_steered_marker_does_not_cover_an_asm_instruction(self):
        found = record.scan('void f(void) {\n    asm volatile("sync");  // steered: orders the store; honest best 4\n}\n')
        self.assertEqual([what for _, what, _ in found], ['inline asm'])

    def test_a_do_while_zero_marked_steered_is_allowed(self):
        source = 'void f(void) {\n    do { x = 1; } while (0);  // steered: a scheduling split; honest best 3\n}\n'
        self.assertEqual(record.scan(source), [])

    def test_a_volatile_marked_steered_is_still_flagged(self):
        found = record.scan('extern volatile int g;  // steered: moves a load; honest best 3\n')
        self.assertEqual([what for _, what, _ in found], ['volatile'])

    def test_a_register_variable_marked_for_another_function_is_flagged(self):
        source = 'void f(void) { register QW row asm("vf10"); }  // vcallms-abi-ok: 0x13A498 particle filter\n'
        self.assertEqual([what for _, what, _ in record.scan(source)], ['register pin'])

    def test_the_vcallms_statement_marked_for_render_globset_tree_is_allowed(self):
        source = 'void f(void) {\n    asm volatile("vcallms 0x1c0" : : "j"(a));  // vcallms-abi-ok: 0x1D5808 microprogram call\n    asm volatile("cfc2.i $0, $vi0" : "=j"(b));  // vcallms-abi-ok: 0x1D5808 microprogram result\n}\n'
        self.assertEqual(record.scan(source), [])

    def test_the_vcallms_statement_without_the_marker_is_flagged(self):
        source = 'void f(void) {\n    asm volatile("vcallms 0x1c0" : : "j"(a));\n}\n'
        self.assertEqual([what for _, what, _ in record.scan(source)], ['inline asm'])

    def test_each_listed_microprogram_allows_its_own_call(self):
        for address, entry in (('1684D0', '60'), ('22FAA0', '60'), ('1664A0', '150')):
            source = ('void f(void) {\n    asm volatile("vcallms 0x%s" : : "j"(a));  // vcallms-abi-ok: 0x%s call\n'
                      '    asm volatile("cfc2.i %%0, $vi0" : "=r"(b));  // vcallms-abi-ok: 0x%s result\n}\n') % (entry, address, address)
            self.assertEqual(record.scan(source), [], address)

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


class ScriptEntryPointTests(unittest.TestCase):
    def test_every_script_that_defines_main_calls_it(self):
        """A script that defines `main()` and never calls it exits 0 and prints nothing (record.py did, once, after an edit cut its last lines)."""
        import glob
        root = os.path.dirname(support.SCRIPTS)
        missing = []
        for path in sorted(glob.glob(os.path.join(support.SCRIPTS, '**', '*.py'), recursive=True)):
            with open(path, encoding='utf-8') as handle:
                text = handle.read()
            if re.search(r'^def main\(', text, re.M) and not re.search(r"^if __name__ == ['\"]__main__['\"]:", text, re.M):
                missing.append(os.path.relpath(path, root))
        self.assertEqual(missing, [])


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


class StatusTests(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.mkdtemp()
        self.saved_root = status.ROOT
        status.configure(self.directory)
        os.makedirs(os.path.join(self.directory, 'config', 'matching'))
        os.makedirs(os.path.join(self.directory, 'config', 'us'))

    def tearDown(self):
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


if __name__ == '__main__':
    unittest.main()
