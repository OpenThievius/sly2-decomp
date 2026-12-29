// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .rodata 0X2A6D88-0X2A6D90 (piece rodata/memcard-memory). Its pointer-to-member constants are PMF (include/pmf.h): each reader copies one whole with
// an ldl/ldr pair (Splat labels its last byte, which split it in two) and passes it on: MemcardMenu_Update, MemcardMenu_Confirm.
// The other globals are as make_data_files.py writes them.
#include "pmf.h"

extern "C" {
void CreateMemoryCardSaveFiles();
}

// data-ok: typed from MemcardMenu_Update, MemcardMenu_Confirm (a pointer to member function, non-virtual, CreateMemoryCardSaveFiles), retail's bytes at 0X2A6D88
extern const PMF g_pmfCreateMemoryCardSaveFiles = {0, -1, {CreateMemoryCardSaveFiles}};
