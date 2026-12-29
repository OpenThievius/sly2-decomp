// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BF950-0X2BF9E4 (piece data/jp), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: retail's bytes at 0X2BF950
unsigned int g_adposSafePoint[32] = {0x42200000, 0, 0, 0, 0x41e26666, 0x41e26666, 0, 0, 0, 0x42200000, 0, 0, 0xc1e26666, 0x41e26666, 0, 0, 0xc2200000, 0, 0, 0, 0xc1e26666, 0xc1e26666, 0, 0, 0, 0xc2200000, 0, 0, 0x41e26666, 0xc1e26666, 0, 0};

// data-ok: retail's bytes at 0X2BF9D0
float g_2bf9d0 = 4e+02f;

// data-ok: retail's bytes at 0X2BF9D4
unsigned int g_2bf9d4 = 0xbf800000;

// data-ok: retail's bytes at 0X2BF9D8
unsigned int g_2bf9d8[2] = {0, 0};

// data-ok: retail's bytes at 0X2BF9E0
float g_2bf9e0 = 0.0f;
