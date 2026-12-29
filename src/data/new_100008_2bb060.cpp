// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB060-0X2BB074 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoPo[];
extern "C" void NewHub();

// data-ok: retail's bytes at 0X2BB060
void *g_classinfoHub[5] = {(void *)g_classinfoPo, (void *)70, (void *)71, (void *)0x240, (void *)NewHub};
