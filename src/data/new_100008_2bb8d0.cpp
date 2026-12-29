// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB8D0-0X2BB8E4 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoGoal[];
extern "C" void func_00113548();

// data-ok: retail's bytes at 0X2BB8D0
void *D_002BB8D0[5] = {(void *)g_classinfoGoal, (void *)178, (void *)179, (void *)80, (void *)func_00113548};
