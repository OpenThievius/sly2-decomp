// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BDC00-0X2BDC60 (piece data/new_154a80), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: retail's bytes at 0X2BDC00
unsigned int g_adiffparams[20] = {0, 0x3f800000, 0x3dcccccd, 0xbe4ccccd, 4, 6, 2, 3, 0x3f800000, 0x3f000000, 4, 6, 4, 6, 0x258, 0x320, 0x12c, 0x258, 0, 0};

// data-ok: retail's bytes at 0X2BDC50
unsigned int g_2bdc50[4] = {1, 0, 0, 0};
