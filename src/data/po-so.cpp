// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2C3BA0-0X2C3C40 (piece data/po-so), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: retail's bytes at 0X2C3BA0
unsigned int g_aaxisCnstr[32] = {0, 0, 0, 0, 0, 0, 0, 0, 0x3f800000, 0, 0, 0, 0, 0x3f800000, 0, 0, 0, 0, 0x3f800000, 0, 0, 0, 0x3f800000, 0, 0, 0x3f800000, 0, 0, 0x3f800000, 0, 0, 0};

// data-ok: retail's bytes at 0X2C3C20
unsigned int g_actkCnstr[8] = {0, 3, 2, 2, 2, 1, 1, 1};
