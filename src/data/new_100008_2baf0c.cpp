// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BAF0C-0X2BAF20 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoJt[];
extern "C" void *NewSly();

// data-ok: retail's bytes at 0X2BAF0C
void *g_classinfoSly[5] = {(void *)g_classinfoJt, (void *)53, (void *)54, (void *)0x2060, (void *)NewSly};
