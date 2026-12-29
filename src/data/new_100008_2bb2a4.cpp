// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB2A4-0X2BB2B8 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoSo[];
extern "C" void NewPrizeSpewer();

// data-ok: retail's bytes at 0X2BB2A4
void *g_classinfoPrizeSpewer[5] = {(void *)g_classinfoSo, (void *)99, (void *)100, (void *)0x170, (void *)NewPrizeSpewer};
