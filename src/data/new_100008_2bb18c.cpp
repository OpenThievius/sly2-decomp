// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB18C-0X2BB1A0 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char D_002BB178[];
extern "C" void NewLaser();

// data-ok: retail's bytes at 0X2BB18C
void *g_classinfoLaser[5] = {(void *)D_002BB178, (void *)85, (void *)86, (void *)0x1d0, (void *)NewLaser};
