// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BAC3C-0X2BAC50 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoXfm[];
extern "C" void NewPathzone();

// data-ok: retail's bytes at 0X2BAC3C
void *g_classinfoPathzone[5] = {(void *)g_classinfoXfm, (void *)17, (void *)18, (void *)0x130, (void *)NewPathzone};
