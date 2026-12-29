// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .data 0X2C49D4-0X2C49F0 (piece data/sdk_2c49d4), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

#include "libcstate.h"

extern LIBCDATA D_002C46D8;

// data-ok: typed from rand (the pointer to the C library state), then the library name of the version stamp ("PsIIlibkernl" and D_002C49E4's "3000"), retail's bytes at 0X2C49D4
struct {
    LIBCSTATE *plibc;
    char chzVersion[12];
} g_preent = {&D_002C46D8.libc, {'P', 's', 'I', 'I', 'l', 'i', 'b', 'k', 'e', 'r', 'n', 'l'}};

// data-ok: retail's bytes at 0X2C49E4
unsigned int D_002C49E4 = 0x30303033;

// data-ok: retail's bytes at 0X2C49E8
unsigned int g_idThreadTop = 0;

// data-ok: retail's bytes at 0X2C49EC
unsigned int g_cchDeci2Putchar = 0;
