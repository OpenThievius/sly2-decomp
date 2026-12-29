// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB90C-0X2BB920 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoGoal[];
extern "C" void func_001135F0();

// data-ok: retail's bytes at 0X2BB90C
void *D_002BB90C[5] = {(void *)g_classinfoGoal, (void *)181, (void *)182, (void *)96, (void *)func_001135F0};
