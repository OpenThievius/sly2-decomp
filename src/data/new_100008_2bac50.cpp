// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BAC50-0X2BAC64 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoXfm[];
extern "C" void NewTarget();

// data-ok: retail's bytes at 0X2BAC50
void *g_classinfoTarget[5] = {(void *)g_classinfoXfm, (void *)18, (void *)20, (void *)0x100, (void *)NewTarget};
