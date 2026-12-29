// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BAE94-0X2BAEA8 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoXfm[];
extern "C" void NewHitFxSensor();

// data-ok: retail's bytes at 0X2BAE94
void *g_classinfoHitFxSensor[5] = {(void *)g_classinfoXfm, (void *)47, (void *)48, (void *)0x110, (void *)NewHitFxSensor};
