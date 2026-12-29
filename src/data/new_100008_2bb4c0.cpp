// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB4C0-0X2BB4D4 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoLo[];
extern "C" void *NewBlot();

// data-ok: retail's bytes at 0X2BB4C0
void *g_classinfoBlot[5] = {(void *)g_classinfoLo, (void *)126, (void *)132, (void *)0x110, (void *)NewBlot};
