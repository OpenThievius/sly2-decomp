// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2C4430-0X2C4470 (piece data/vifs), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: retail's bytes at 0X2C4430
unsigned int g_acbVifUnpack[16] = {4, 2, 1, 0xffffffff, 8, 4, 2, 0xffffffff, 12, 6, 3, 0xffffffff, 16, 8, 4, 2};
