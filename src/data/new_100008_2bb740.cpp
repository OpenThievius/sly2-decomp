// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB740-0X2BB754 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoGoalAnim[];
extern "C" void func_001130E8();

// data-ok: retail's bytes at 0X2BB740
void *D_002BB740[5] = {(void *)g_classinfoGoalAnim, (void *)158, (void *)159, (void *)80, (void *)func_001130E8};
