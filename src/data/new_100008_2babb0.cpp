// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BABB0-0X2BABC4 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoXfm[];
extern "C" void NewCrv();

// data-ok: retail's bytes at 0X2BABB0
void *g_classinfoCrv[5] = {(void *)g_classinfoXfm, (void *)10, (void *)15, (void *)0x190, (void *)NewCrv};
