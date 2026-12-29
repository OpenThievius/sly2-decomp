// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BBA4C-0X2BBA60 (piece data/puffer-slotheap), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoGoal[];
extern "C" void NewGoalPartnerAttackSly();

// data-ok: retail's bytes at 0X2BBA4C
void *g_classinfoGoalPartnerAttackSly[5] = {(void *)g_classinfoGoal, (void *)197, (void *)198, (void *)64, (void *)NewGoalPartnerAttackSly};
