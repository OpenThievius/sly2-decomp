// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB81C-0X2BB830 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoGoal[];
extern "C" void NewGoalScript();

// data-ok: retail's bytes at 0X2BB81C
void *g_classinfoGuardScriptBeh[5] = {(void *)g_classinfoGoal, (void *)169, (void *)170, (void *)96, (void *)NewGoalScript};
