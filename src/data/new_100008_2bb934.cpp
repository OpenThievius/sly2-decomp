// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB934-0X2BB948 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoGoal[];
extern "C" void NewGoalGotoTarget();

// data-ok: retail's bytes at 0X2BB934
void *g_classinfoGoalGotoTarget[5] = {(void *)g_classinfoGoal, (void *)183, (void *)184, (void *)112, (void *)NewGoalGotoTarget};
