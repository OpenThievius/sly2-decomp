// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .rodata 0X2A6BA8-0X2A6BB0, listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

#include "pmf.h"

extern "C" void LoadMemoryCardSaveSlots();

// data-ok: typed from SetSaveState (a pointer to member function, non-virtual, LoadMemoryCardSaveSlots), retail's bytes at 0X2A6BA8
extern const PMF g_2a6ba8 = {0, -1, {LoadMemoryCardSaveSlots}};
