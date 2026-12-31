#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Regression tests of the VU assembler and disassembler, and the proof that the programs of src/vu/ are the executable's (skipped without
one). Run them all with `make test`, all but the repository scans with `make test-fast`."""
import os
import struct
import unittest

import support  # noqa: F401  (puts scripts/ on sys.path)
import vuasm  # noqa: E402
import vudis  # noqa: E402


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

    def test_branch_past_the_end_of_micro_memory_wraps(self):
        lower = 0x20 << 25 | (1909 - 88) & 0x7FF
        self.assertEqual(vuasm.assemble_lower('b L1909', 87), lower)

    def test_length_operation_keeps_its_fields(self):
        text = 'erleng.xyz P, vf18'
        self.assertEqual(vudis.decode_lower(vuasm.assemble_lower(text, 0), 0), text)

    def test_unreproducible_instruction_is_kept_as_raw_words(self):
        data = bytes.fromhex('0000000000000000') + bytes.fromhex('3c03000700000003')  # a lower word the text cannot express
        lines, raw = vuasm.source_lines(data)
        self.assertEqual((raw, vuasm.assemble('\n'.join(lines))), (1, data))

    def test_listing_of_vudis_is_accepted(self):
        text = '    0  0x000  nop                                          | nop                                      [e]\n'
        self.assertEqual(vuasm.assemble(text), bytes.fromhex('3c030080ff020040'))


class ProgramSourceTests(unittest.TestCase):
    """The `.vsm` syntax: names for what the plain text of vudis.py writes as numbers."""

    def assertSameCode(self, source, plain):
        self.assertEqual(vuasm.ProgramSource(source).code, vuasm.assemble(plain))

    def test_register_name_with_a_field(self):
        self.assertSameCode('.reg row, vf1\n.reg point, vf12\nmulax.xy ACC, row, point.x | nop', 'mulax.xy ACC, vf1, vf12x | nop')

    def test_constant_expression_as_an_offset(self):
        self.assertSameCode('BASE = 3\n.reg top, vi4\nnop | lq.xyzw vf1, BASE + 1(top) ; a comment', 'nop | lq.xyzw vf1, 4(vi4)')

    def test_register_name_with_increment(self):
        self.assertSameCode('.reg out, vi7\nnop | sqi.xyw vf13, (out++)', 'nop | sqi.xyw vf13, (vi7++)')

    def test_branch_to_a_label_further_on(self):
        self.assertSameCode('nop | b done\nnop | nop\ndone:\nnop[e] | nop', 'nop | b L2\nnop | nop\nnop | nop [e]')

    def test_float_constant_by_name(self):
        self.assertSameCode('LIMIT = 255.0\nnop | loi LIMIT', 'nop | loi 255.0 [i]')

    def test_entry_at_its_address(self):
        self.assertEqual(vuasm.ProgramSource('nop | nop\n.entry draw, 0x8\nnop | nop').entries, {'draw': 8})

    def test_moved_entry_is_an_error(self):
        with self.assertRaisesRegex(vuasm.AssemblyError, 'line 2: entry draw is at 0x8'):
            vuasm.ProgramSource('nop | nop\n.entry draw, 0x10\nnop | nop')

    def test_register_name_moved_by_a_later_reg(self):
        self.assertSameCode('.reg point, vf3\nnop | lq.xyzw point, 0(vi1)\n.reg point, vf4\nnop | lq.xyzw point, 0(vi1)',
                            'nop | lq.xyzw vf3, 0(vi1)\nnop | lq.xyzw vf4, 0(vi1)')

    def test_float_constant_as_raw_bits(self):
        self.assertSameCode('nop | loi bits(0x3FC00000)', 'nop | loi 1.5 [i]')

    def test_label_as_an_instruction_index(self):
        self.assertSameCode('nop | iaddiu vi1, vi0, later\nlater:\nnop | nop', 'nop | iaddiu vi1, vi0, 1\nnop | nop')

    def test_lines_for_one_version(self):
        source = '.if VERSION_EU\nBAND = 2\n.else\nBAND = 1\n.endif\nnop | iaddiu vi1, vi0, BAND'
        self.assertEqual([vuasm.ProgramSource(source, defined).code for defined in ((), ('VERSION_EU',))],
                         [vuasm.assemble(f'nop | iaddiu vi1, vi0, {band}') for band in (1, 2)])

    def test_unclosed_version_block_is_an_error(self):
        with self.assertRaisesRegex(vuasm.AssemblyError, 'without .endif'):
            vuasm.ProgramSource('.if VERSION_EU\nnop | nop')

    def test_unknown_name_is_an_error(self):
        with self.assertRaises(vuasm.AssemblyError):
            vuasm.ProgramSource('nop | iaddiu vi1, vi0, MISSING')

    def test_name_defined_twice_is_an_error(self):
        with self.assertRaisesRegex(vuasm.AssemblyError, 'already defined'):
            vuasm.ProgramSource('SIZE = 1\n.reg SIZE, vf1')


class UploadedImageTests(unittest.TestCase):
    def test_chunks_are_joined_without_their_codes(self):
        first, second = bytes(range(8)), bytes(range(8, 16))
        stream = struct.pack('<II', 0, 0x4A010000) + first + struct.pack('<II', 0, 0x4A010001) + second
        self.assertEqual(vuasm.uploaded_image(stream), first + second)

    def test_chunk_for_another_address_is_an_error(self):
        with self.assertRaises(vuasm.AssemblyError):
            vuasm.uploaded_image(struct.pack('<II', 0, 0x4A010100) + bytes(8))


class RetailProgramTests(unittest.TestCase):
    """Each program of src/vu/ against the contributor's own executables: the same bytes, in both versions."""

    def check_executable(self, name, defined=()):
        executable = os.path.join(vuasm.REPOSITORY, 'work', 'elf', name)
        if not os.path.exists(executable):
            self.skipTest(f'needs your own work/elf/{name}')
        section = dict(vuasm.sections(executable))['.vutext']
        for source, (start, end) in vuasm.PROGRAMS.items():
            with self.subTest(source=source):
                # the address only: a failure must not print the game's bytes
                self.assertIsNone(vuasm.first_difference(vuasm.read_program(source, defined).code, vuasm.uploaded_image(section[start:end])))

    def test_programs_equal_the_us_executable(self):
        self.check_executable('SCUS_973.16')

    def test_programs_equal_the_pal_executable(self):
        self.check_executable('SCES_525.29', ('VERSION_EU',))


class ProgramEntryTests(unittest.TestCase):
    def test_movie_program_entries(self):
        self.assertEqual(sorted(vuasm.read_program('src/vu/movie.vsm').entries.values()), [0x000, 0x030, 0x060, 0x090, 0x0C0, 0x100, 0x140, 0x650])

    def test_outline_program_entries(self):
        self.assertEqual(sorted(vuasm.read_program('src/vu/outline.vsm').entries.values()), [0x000, 0x738, 0x7F0])

    def test_blip_program_entries(self):
        self.assertEqual(sorted(vuasm.read_program('src/vu/blip.vsm').entries.values()), [0x000, 0x390, 0x870])

    def test_shadow_volume_program_entries(self):
        self.assertEqual(sorted(vuasm.read_program('src/vu/shadow.vsm').entries.values()), [0x0000, 0x1910, 0x1A68, 0x1AA0, 0x1C48])

    def test_main_renderer_program_entries(self):
        self.assertEqual(sorted(vuasm.read_program('src/vu/renderer.vsm').entries.values()), [0x0000, 0x2E20, 0x2E68, 0x2EB0, 0x2EE8, 0x2EF8, 0x2F80, 0x2FC8, 0x3358, 0x3628, 0x37A8, 0x3AB0])


if __name__ == '__main__':
    unittest.main()
