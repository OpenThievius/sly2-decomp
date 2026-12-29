// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BAE58-0X2BAE6C (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoXfm[];
extern "C" void func_001114A8();

// data-ok: retail's bytes at 0X2BAE58
void *g_classinfoCamobj[5] = {(void *)g_classinfoXfm, (void *)44, (void *)45, (void *)0x140, (void *)func_001114A8};
