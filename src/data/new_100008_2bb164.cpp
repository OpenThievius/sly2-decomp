// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB164-0X2BB178 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoSo[];
extern "C" void NewButton();

// data-ok: retail's bytes at 0X2BB164
void *g_classinfoButton[5] = {(void *)g_classinfoSo, (void *)83, (void *)84, (void *)0x300, (void *)NewButton};
