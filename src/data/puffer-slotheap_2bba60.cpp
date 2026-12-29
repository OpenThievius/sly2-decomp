// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .data 0X2BBA60-0X2BBAF0 (piece data/puffer-slotheap), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

#include "bspnode.h"

extern char g_classinfoGoal[];
extern "C" void func_001139D8();
extern "C" void CompareBytes4();
extern "C" void CompareBytes8();
extern "C" void CompareBytes12();
extern "C" void func_00116D00();

// data-ok: typed from PvtGetCidC6 (the class record), CloneBspc and PruneBsp (the planes the static BSP nodes point at), retail's bytes at 0X2BBA60
BSPCLASSDATA D_002BBA60 = {{(void *)g_classinfoGoal, (void *)198, (void *)199, (void *)64, (void *)func_001139D8, 0, 0, 0, 0, 0, 0, 0, (void *)CompareBytes4, 0, 0, 0, (void *)CompareBytes8, 0, 0, 0, (void *)CompareBytes12, 0, 0, 0, (void *)func_00116D00, 0, 0, 0}, {{0, 0, 0, 0xccbebc20}}, {{0, 0, 0, 0}}};
