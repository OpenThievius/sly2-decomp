// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB36C-0X2BB380 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoLo[];
extern "C" void NewAseg();

// data-ok: retail's bytes at 0X2BB36C
void *g_classinfoAseg[5] = {(void *)g_classinfoLo, (void *)109, (void *)111, (void *)192, (void *)NewAseg};
