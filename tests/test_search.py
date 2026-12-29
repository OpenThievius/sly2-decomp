#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Regression tests of the searches for a fix: permute, rules, mutate, harvest, sitesearch, tsearch and the guards around them. Run them all with `make test`, all but the repository scans with `make test-fast`."""
import os
import shutil
import tempfile
import random
import unittest

import support  # noqa: F401  (puts scripts/ on sys.path)
import adopt  # noqa: E402
import classify_diffs  # noqa: E402
import boundaries  # noqa: E402
import credit_audit  # noqa: E402
import harvest  # noqa: E402
import idioms  # noqa: E402
import meaning_rewrites  # noqa: E402
import mutate  # noqa: E402
import neighborhood  # noqa: E402
import permute  # noqa: E402
import permute_stores  # noqa: E402
import search_guard  # noqa: E402
import status  # noqa: E402
import sitesearch  # noqa: E402
import source_tree  # noqa: E402
import tsearch  # noqa: E402
import boundary_suspects  # noqa: E402
import rules  # noqa: E402
import regalloc  # noqa: E402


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


class FingerprintTests(unittest.TestCase):
    def test_a_touched_file_with_the_same_content_keeps_its_digest(self):
        import scorer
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
        with tempfile.NamedTemporaryFile('w', suffix='.txt', delete=False) as handle:
            handle.write('0x2396C0\n')
        before = scorer.content_digest(handle.name)
        with open(handle.name, 'a') as again:
            again.write('0x23E308\n')
        self.assertNotEqual(scorer.content_digest(handle.name), before)
        os.remove(handle.name)


class AdoptTieTests(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.mkdtemp()
        self.sources = os.path.join(self.directory, 'fn')
        self.stage = os.path.join(self.directory, 'stage')
        os.makedirs(self.sources)
        os.makedirs(self.stage)
        self.saved = (adopt.SOURCES, adopt.scorer.judge)
        adopt.SOURCES = self.sources
        adopt.scorer.judge = lambda address, text, lang='c++': 0

    def tearDown(self):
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
        self.module = importlib.import_module('try')
        self.directory = tempfile.mkdtemp()
        self.saved = (self.module.LAB, self.module.toolchain_fingerprint)
        self.module.LAB = self.directory
        self.source = os.path.join(self.directory, 'a.cpp')
        with open(self.source, 'w') as handle:
            handle.write('int f();\n')

    def tearDown(self):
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

    def test_a_declaration_without_extern_c_can_return_a_pointer(self):
        source = ['void *CStackFrame_Construct(void *);', 'void Run() {', '    CStackFrame_Construct(frame);', '}']
        rng = random.Random(3)
        found = {mutate.flip_callee_return(source, 0, rng)[0] for _ in range(40)}
        self.assertEqual(found, {'void CStackFrame_Construct(void *);'})

    def test_a_void_declaration_without_extern_c_can_return_int_or_a_pointer(self):
        source = ['void Construct(void *);', 'void Run() {', '    Construct(frame);', '}']
        rng = random.Random(3)
        found = {mutate.flip_callee_return(source, 0, rng)[0] for _ in range(60)}
        self.assertEqual(found, {'int Construct(void *);', 'void *Construct(void *);'})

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
        wall, saved = 0x10, search_guard.STATUS_ROWS  # a row of our own: the committed table may hold no wall at all
        row = {'address': '0x10', 'name': 'f', 'kind': 'soft', 'class': 'tie', 'reason': 'r', 'unlock': 'u'}
        search_guard.STATUS_ROWS = lambda: {wall: row}
        os.environ.pop('SEARCH_INCLUDE_WALLS', None)
        try:
            self.assertTrue(search_guard.skipped(wall).startswith('wall'))
            os.environ['SEARCH_INCLUDE_WALLS'] = '1'
            self.assertIsNone(search_guard.skipped(wall))
        finally:
            search_guard.STATUS_ROWS = saved
            os.environ.pop('SEARCH_INCLUDE_WALLS', None)

    def test_a_permanent_blocker_is_skipped(self):
        import csv
        with open(search_guard.BLOCKERS, encoding='utf-8') as handle:
            blocker = int(next(csv.DictReader(handle, delimiter='\t'))['address'], 16)
        self.assertTrue(search_guard.skipped(blocker).startswith('permanent blocker'))

    def test_a_function_whose_source_holds_inline_asm_is_skipped(self):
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
        """mutate.py's textual commute turned `a * b + c` into `a * c + b` (asinf, docs/matching/ideas.md); the parsed one cannot."""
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


class RegallocGasDialectTests(unittest.TestCase):
    def test_a_bare_vf_register_gets_a_dollar_sign(self):
        self.assertEqual(regalloc.gas_dialect('\tqmtc2.ni\t$3,vf1'), '\tqmtc2.ni\t$3,$vf1')

    def test_a_broadcast_field_register_keeps_its_field(self):
        self.assertEqual(regalloc.gas_dialect('\tvmulx.xyzw\tvf3,vf2,vf1x'), '\tvmulx.xyzw\t$vf3,$vf2,$vf1x')

    def test_the_accumulator_is_spelled_with_a_dollar_sign_on_a_vu_line(self):
        self.assertEqual(regalloc.gas_dialect('\tvadda.xyzw\tACC,vf2,vf0'), '\tvadda.xyzw\t$ACC,$vf2,$vf0')

    def test_a_line_without_a_vf_register_is_left_alone(self):
        self.assertEqual(regalloc.gas_dialect('\tlui\t$2,%hi(ACC)'), '\tlui\t$2,%hi(ACC)')

    def test_the_line_count_stays_the_same(self):
        self.assertEqual(len(regalloc.gas_dialect('a\nsqc2\tvf1,0($sp)\nb').split('\n')), 3)


class RegallocOptionsTests(unittest.TestCase):
    def test_a_function_with_a_movables_row_is_dumped_with_the_flag(self):
        self.assertTrue(regalloc.address_options(0x1BEB28)['movables'])

    def test_a_function_without_a_movables_row_is_dumped_without_the_flag(self):
        self.assertFalse(regalloc.address_options(0x100000)['movables'])

    def test_the_options_are_the_ones_compile_assembly_takes(self):
        self.assertEqual(sorted(regalloc.address_options(0x1F6068)), ['flags', 'movables', 'vu0'])


if __name__ == '__main__':
    unittest.main()
