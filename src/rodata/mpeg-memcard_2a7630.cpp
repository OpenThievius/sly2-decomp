// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .rodata 0X2A7630-0X2A7638, listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

#include "pmf.h"

extern "C" void RunStgSwitch();

// data-ok: typed from SetStgSwitchHitter (a pointer to member function, non-virtual, RunStgSwitch), retail's bytes at 0X2A7630
extern const PMF D_002A7630 = {0, -1, {RunStgSwitch}};
