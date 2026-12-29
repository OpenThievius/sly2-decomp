// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB27C-0X2BB290 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoSo[];
extern "C" void func_001123C8();

// data-ok: retail's bytes at 0X2BB27C
void *D_002BB27C[5] = {(void *)g_classinfoSo, (void *)97, (void *)98, (void *)0x160, (void *)func_001123C8};
