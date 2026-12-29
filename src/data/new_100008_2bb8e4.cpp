// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB8E4-0X2BB8F8 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoGoal[];
extern "C" void func_00113580();

// data-ok: retail's bytes at 0X2BB8E4
void *D_002BB8E4[5] = {(void *)g_classinfoGoal, (void *)179, (void *)180, (void *)64, (void *)func_00113580};
