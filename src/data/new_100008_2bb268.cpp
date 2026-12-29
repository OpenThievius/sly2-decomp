// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB268-0X2BB27C (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoSo[];
extern "C" void NewSlotSo();

// data-ok: retail's bytes at 0X2BB268
void *g_classinfoSlotSo[5] = {(void *)g_classinfoSo, (void *)96, (void *)97, (void *)0x250, (void *)NewSlotSo};
