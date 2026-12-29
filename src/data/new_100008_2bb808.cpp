// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB808-0X2BB81C (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoGoalFollowCrv[];
extern "C" void NewGoalFollowCrvVjoy();

// data-ok: retail's bytes at 0X2BB808
void *g_classinfoGoalFollowCrvVjoy[5] = {(void *)g_classinfoGoalFollowCrv, (void *)168, (void *)169, (void *)224, (void *)NewGoalFollowCrvVjoy};
