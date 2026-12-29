// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BE540-0X2BE590 (piece data/new_167320), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: retail's bytes at 0X2BE540
unsigned int g_agrfStmaskFromCweight[6] = {0, 0x54545454, 0x50505050, 0x40404040, 0, 0};

// data-ok: retail's bytes at 0X2BE558
unsigned int g_aupkFromCweight[6] = {0xffffffff, 2, 6, 10, 14, 0};

// data-ok: retail's bytes at 0X2BE570
unsigned int D_002BE570[4] = {0, 0, 0x3fc00000, 0};

// data-ok: retail's bytes at 0X2BE580
unsigned int D_002BE580[4] = {0, 0, 0, 0};
