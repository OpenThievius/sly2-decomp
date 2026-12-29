// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BAC14-0X2BAC28 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoXfm[];
extern "C" void NewCameraZone();

// data-ok: retail's bytes at 0X2BAC14
void *g_classinfoCameraZone[5] = {(void *)g_classinfoXfm, (void *)15, (void *)16, (void *)0x1c0, (void *)NewCameraZone};
