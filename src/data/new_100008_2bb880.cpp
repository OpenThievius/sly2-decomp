// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB880-0X2BB894 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoGoal[];
extern "C" void func_00113468();

// data-ok: retail's bytes at 0X2BB880
void *g_classinfoZoneScriptBeh[5] = {(void *)g_classinfoGoal, (void *)174, (void *)175, (void *)64, (void *)func_00113468};
