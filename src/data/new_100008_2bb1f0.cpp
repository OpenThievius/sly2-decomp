// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB1F0-0X2BB204 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoSo[];

// data-ok: retail's bytes at 0X2BB1F0
void *D_002BB1F0[5] = {(void *)g_classinfoSo, (void *)90, (void *)96, (void *)0x230, 0};
