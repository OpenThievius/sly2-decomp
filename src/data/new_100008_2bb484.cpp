// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB484-0X2BB498 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoLo[];
extern "C" void NewPath();

// data-ok: retail's bytes at 0X2BB484
void *D_002BB484[5] = {(void *)g_classinfoLo, (void *)123, (void *)124, (void *)96, (void *)NewPath};
