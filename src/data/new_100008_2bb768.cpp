// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB768-0X2BB77C (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoGoalAnim[];
extern "C" void NewGoalHit();

// data-ok: retail's bytes at 0X2BB768
void *g_classinfoGoalHit[5] = {(void *)g_classinfoGoalAnim, (void *)160, (void *)164, (void *)192, (void *)NewGoalHit};
