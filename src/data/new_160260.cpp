// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2C44F0-0X2C45F0 (piece data/new_160260), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern "C" char g_2dded0[];

extern unsigned int g_ptXfRangeNone[];

// data-ok: retail's bytes at 0X2C44F0
void *g_xfIdentity[64] = {(void *)0x3f800000, 0, 0, 0, 0, (void *)0x3f800000, 0, 0, 0, 0, (void *)0x3f800000, 0, 0, 0, 0, (void *)0x3f800000, (void *)0x3f800000, 0, 0, 0, 0, (void *)0x3f800000, 0, 0, 0, 0, (void *)0x3f800000, 0, 0, 0, 0, (void *)0x3f800000, (void *)0xff7fffff, (void *)0x7f7fffff, (void *)g_2dded0, (void *)&g_ptXfRangeNone[1], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
