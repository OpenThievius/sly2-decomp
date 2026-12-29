// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BD830-0X2BD854 (piece data/cm_14d478), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: retail's bytes at 0X2BD830
unsigned int g_posCmEyeDefault[4] = {0, 0xc4fa0000, 0x43fa0000, 0};

// data-ok: retail's bytes at 0X2BD840
unsigned int g_posCmTargetDefault[4] = {0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BD850
float g_dtCmJolt = 0.5f;
