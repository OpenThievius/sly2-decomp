// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BAD54-0X2BAD68 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoExpl[];
extern "C" void func_00111170();

// data-ok: retail's bytes at 0X2BAD54
void *g_classinfoExplg[5] = {(void *)g_classinfoExpl, (void *)31, (void *)32, (void *)240, (void *)func_00111170};
