// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB8BC-0X2BB8D0 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoGoal[];
extern "C" void NewGoalGrab();

// data-ok: retail's bytes at 0X2BB8BC
void *g_classinfoGoalGrab[5] = {(void *)g_classinfoGoal, (void *)177, (void *)178, (void *)112, (void *)NewGoalGrab};
