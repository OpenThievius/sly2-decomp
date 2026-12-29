// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BE918-0X2BE950 (piece data/binoc-joy), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: retail's bytes at 0X2BE918
unsigned int g_svLandingNormal[2] = {0xc3960000, 0};

// data-ok: retail's bytes at 0X2BE920
unsigned int D_002BE920[4] = {0x41c80000, 0, 0x3e800000, 0};

// data-ok: retail's bytes at 0X2BE930
unsigned int D_002BE930[4] = {0x447a0000, 0, 0x3e800000, 0};

// data-ok: retail's bytes at 0X2BE940
unsigned int D_002BE940[4] = {0x437a0000, 0, 0x3f000000, 0};
