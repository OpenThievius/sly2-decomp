// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BD8B0-0X2BD910 (piece data/cm_14e270), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: retail's bytes at 0X2BD8B0
unsigned int g_acpointCmRing[9] = {1, 5, 10, 12, 15, 12, 10, 5, 1};

// data-ok: retail's bytes at 0X2BD8D4
float D_002BD8D4 = 4.0f;

// data-ok: retail's bytes at 0X2BD8D8
float D_002BD8D8 = 125.0f;

// data-ok: retail's bytes at 0X2BD8DC
float D_002BD8DC = 1.5e+03f;

// data-ok: retail's bytes at 0X2BD8E0
unsigned int g_smpCmNearClip[4] = {0x451c4000, 0, 0x3e800000, 0};

// data-ok: retail's bytes at 0X2BD8F0
unsigned int D_002BD8F0[4] = {0xc37a0000, 0xc37a0000, 0xc37a0000, 0};

// data-ok: retail's bytes at 0X2BD900
unsigned int D_002BD900[4] = {0x437a0000, 0x437a0000, 0x437a0000, 0};
