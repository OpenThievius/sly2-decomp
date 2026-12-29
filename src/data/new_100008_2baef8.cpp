// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BAEF8-0X2BAF0C (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoStep[];

// data-ok: retail's bytes at 0X2BAEF8
void *g_classinfoJt[5] = {(void *)g_classinfoStep, (void *)52, (void *)56, (void *)0x1320, 0};
