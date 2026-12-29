// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .data 0X2C0BF8-0X2C0C04 (piece data/rog-path), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

#include "rogpath.h"

extern ROGPATHTABLES g_2c0ac4;

// data-ok: typed from func_001BEE10 (one row of 26 ints per ROGWINDOW)
int *D_002C0BF8[2] = {g_2c0ac4.arow[0], g_2c0ac4.arow[1]};

// data-ok: retail's bytes at 0X2C0C00
float g_sPcgtEpsilon = 0.01f;
