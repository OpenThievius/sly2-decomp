// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB7B8-0X2BB7CC (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoGoal[];
extern "C" void NewGoalReact();

// data-ok: retail's bytes at 0X2BB7B8
void *g_classinfoGoalReact[5] = {(void *)g_classinfoGoal, (void *)164, (void *)165, (void *)80, (void *)NewGoalReact};
