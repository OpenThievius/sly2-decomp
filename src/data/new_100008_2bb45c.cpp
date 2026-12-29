// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB45C-0X2BB470 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoLo[];
extern "C" void NewRhythm();

// data-ok: retail's bytes at 0X2BB45C
void *g_classinfoRhythm[5] = {(void *)g_classinfoLo, (void *)121, (void *)122, (void *)0x10b0, (void *)NewRhythm};
