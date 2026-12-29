// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2C3C90-0X2C3CB8 (piece data/new_204250), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: retail's bytes at 0X2C3C90
float D_002C3C90[2] = {1.5f, 0.0f};

// data-ok: retail's bytes at 0X2C3C98
unsigned int g_smpStepHullCompress[4] = {0x453b8000, 0, 0x3eb33333, 0};

// data-ok: retail's bytes at 0X2C3CA8
unsigned int g_smpStepHullExpand[4] = {0x453b8000, 0, 0x3f000000, 0};
