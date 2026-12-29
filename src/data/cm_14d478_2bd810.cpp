// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BD810-0X2BD824 (piece data/cm_14d478), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: retail's bytes at 0X2BD810
unsigned int g_smpCmStereo[3] = {0x41a00000, 0x41200000, 0x3f000000};

// data-ok: retail's bytes at 0X2BD81C
float D_002BD81C = 5e+02f;

// data-ok: retail's bytes at 0X2BD820
float D_002BD820 = 2e+04f;
