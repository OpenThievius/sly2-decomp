// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB790-0X2BB7A4 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoGoalHit[];
extern "C" void func_001131C8();

// data-ok: retail's bytes at 0X2BB790
void *D_002BB790[5] = {(void *)g_classinfoGoalHit, (void *)162, (void *)163, (void *)192, (void *)func_001131C8};
