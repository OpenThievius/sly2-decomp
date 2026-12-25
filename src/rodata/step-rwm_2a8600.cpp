// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .rodata 0X2A8600-0X2A8614, listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

#include "pmf.h"

extern "C" void func_00206170();

// data-ok: typed from InitGuard, retail's bytes at 0X2A8600
extern const float D_002A8600 = 3.4028235e+38f;

// data-ok: typed from InitGuard, retail's bytes at 0X2A8604
extern const float D_002A8604 = -3.4028235e+38f;

// data-ok: typed from PostGuardLoad (a pointer to member function, non-virtual, func_00206170), retail's bytes at 0X2A8608
extern const PMF D_002A8608 = {0, -1, {func_00206170}};

// data-ok: typed from OnGuardRemove, retail's bytes at 0X2A8610
extern const float D_002A8610 = -3.4028235e+38f;
