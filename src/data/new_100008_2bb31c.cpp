// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB31C-0X2BB330 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoSo[];
extern "C" void NewFragile();

// data-ok: retail's bytes at 0X2BB31C
void *g_classinfoFragile[5] = {(void *)g_classinfoSo, (void *)105, (void *)106, (void *)0x1a0, (void *)NewFragile};
