// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2C4408-0X2C4430 (piece data/new_225aa8), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: retail's bytes at 0X2C4408
unsigned int g_smpTankAim[4] = {0x40a00000, 0, 0x3f000000, 0};

// data-ok: retail's bytes at 0X2C4418
float g_lmTankZoomSmpScale[2] = {1.0f, 4.0f};

// data-ok: retail's bytes at 0X2C4420
float g_clqTankZoomRate[4] = {2.0f, 0.0f, -1.0f, 0.0f};
