// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BFA90-0X2BFAD4 (piece data/new_1a1148), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: retail's bytes at 0X2BFA90
unsigned int D_002BFA90[4] = {0, 0x41200000, 0x3c23d70a, 0};

// data-ok: retail's bytes at 0X2BFAA0
float g_clqZapFlashAlpha[4] = {1.0f, 0.0f, -0.75f, 0.0f};

// data-ok: retail's bytes at 0X2BFAB0
float g_clqZapFlashPulse[4] = {0.7f, 0.3f, 0.0f, 0.0f};

// data-ok: retail's bytes at 0X2BFAC0
unsigned int g_smpZapHeading[3] = {0x40600000, 0, 0x3f000000};

// data-ok: retail's bytes at 0X2BFACC
float D_002BFACC = 0.25f;

// data-ok: retail's bytes at 0X2BFAD0
float g_svZapKnockUpMin = 7e+02f;
