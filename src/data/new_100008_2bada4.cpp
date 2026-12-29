// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BADA4-0X2BADB8 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoXfm[];
extern "C" void func_00111260();

// data-ok: retail's bytes at 0X2BADA4
void *g_classinfoAttachPt[5] = {(void *)g_classinfoXfm, (void *)35, (void *)38, (void *)0x180, (void *)func_00111260};
