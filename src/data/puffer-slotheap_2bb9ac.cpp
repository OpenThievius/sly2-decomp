// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB9AC-0X2BB9C0 (piece data/puffer-slotheap), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoGoal[];
extern "C" void NewGoalFlee();

// data-ok: retail's bytes at 0X2BB9AC
void *g_classinfoGoalFlee[5] = {(void *)g_classinfoGoal, (void *)189, (void *)190, (void *)80, (void *)NewGoalFlee};
