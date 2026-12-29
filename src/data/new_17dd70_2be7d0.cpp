// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BE7D0-0X2BE820 (piece data/new_17dd70), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: retail's bytes at 0X2BE7D0
unsigned int g_vecSoHitKnockDefault[4] = {0x43960000, 0x42480000, 0, 0};

// data-ok: retail's bytes at 0X2BE7E0
unsigned int g_lmSoHitKnockDefault[2] = {0, 0x44480000};

// data-ok: retail's bytes at 0X2BE7E8
float g_2be7e8[2] = {1e+03f, 0.0f};

// data-ok: retail's bytes at 0X2BE7F0
unsigned int g_smpMountVolume[4] = {0x3f800000, 0, 0x3f000000, 0};

// data-ok: retail's bytes at 0X2BE800
unsigned int g_smpMountMatrix[4] = {0x41c80000, 0, 0x3e800000, 0};

// data-ok: retail's bytes at 0X2BE810
unsigned int D_002BE810[4] = {0, 0x40a00000, 0, 0};
