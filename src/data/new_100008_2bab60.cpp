// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BAB60-0X2BAB74 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoXfm[];
extern "C" void func_00110BB8();

// data-ok: retail's bytes at 0X2BAB60
void *g_classinfoClonePool[5] = {(void *)g_classinfoXfm, (void *)6, (void *)8, (void *)0x100, (void *)func_00110BB8};
