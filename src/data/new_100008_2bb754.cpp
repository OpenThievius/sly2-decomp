// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB754-0X2BB768 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoGoalAnim[];
extern "C" void NewGoalTrack();

// data-ok: retail's bytes at 0X2BB754
void *D_002BB754[5] = {(void *)g_classinfoGoalAnim, (void *)159, (void *)160, (void *)96, (void *)NewGoalTrack};
