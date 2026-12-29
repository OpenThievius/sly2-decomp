// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BBA10-0X2BBA24 (piece data/puffer-slotheap), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoGoal[];
extern "C" void NewGoalPartnerFollow();

// data-ok: retail's bytes at 0X2BBA10
void *g_classinfoGoalPartnerFollow[5] = {(void *)g_classinfoGoal, (void *)194, (void *)195, (void *)160, (void *)NewGoalPartnerFollow};
