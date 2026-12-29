// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BAF20-0X2BAF34 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoJt[];
extern "C" void *NewMurray();

// data-ok: retail's bytes at 0X2BAF20
void *g_classinfoMurray[5] = {(void *)g_classinfoJt, (void *)54, (void *)55, (void *)0x1b00, (void *)NewMurray};
