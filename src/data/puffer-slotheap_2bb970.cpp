// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB970-0X2BB984 (piece data/puffer-slotheap), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoGoal[];
extern "C" void NewGoalGoto();

// data-ok: retail's bytes at 0X2BB970
void *g_classinfoGoalGoto[5] = {(void *)g_classinfoGoal, (void *)186, (void *)187, (void *)208, (void *)NewGoalGoto};
