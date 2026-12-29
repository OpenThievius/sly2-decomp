// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BAD40-0X2BAD54 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoXfm[];

// data-ok: retail's bytes at 0X2BAD40
void *g_classinfoExpl[5] = {(void *)g_classinfoXfm, (void *)30, (void *)34, (void *)224, 0};
