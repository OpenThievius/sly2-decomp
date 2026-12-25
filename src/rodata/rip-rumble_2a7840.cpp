// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .rodata 0X2A7840-0X2A7848, listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

#include "pmf.h"

extern "C" void func_001D3FF0();

// data-ok: typed from AdjustVehicleNewXp (a pointer to member function, non-virtual, func_001D3FF0), retail's bytes at 0X2A7840
extern const PMF D_002A7840 = {0, -1, {func_001D3FF0}};
