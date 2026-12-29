// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB7E0-0X2BB7F4 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoGoal[];
extern "C" void NewGoalFollowCrv();

// data-ok: retail's bytes at 0X2BB7E0
void *g_classinfoGoalFollowCrv[5] = {(void *)g_classinfoGoal, (void *)166, (void *)169, (void *)192, (void *)NewGoalFollowCrv};
