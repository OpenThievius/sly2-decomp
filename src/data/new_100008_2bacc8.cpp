// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BACC8-0X2BACDC (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoVolume[];
extern "C" void NewVolbtn();

// data-ok: retail's bytes at 0X2BACC8
void *g_classinfoVolbtn[5] = {(void *)g_classinfoVolume, (void *)24, (void *)26, (void *)0x2d0, (void *)NewVolbtn};
