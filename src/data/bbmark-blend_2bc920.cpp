// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BC920-0X2BC934 (piece data/bbmark-blend), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: retail's bytes at 0X2BC920
unsigned int D_002BC920[4] = {0x432f0000, 0, 0, 0};

// data-ok: retail's bytes at 0X2BC930
float g_dtBentleyActiveDelay = 2.0f;
