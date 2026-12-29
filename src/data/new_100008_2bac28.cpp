// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BAC28-0X2BAC3C (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoXfm[];
extern "C" void NewSensor();

// data-ok: retail's bytes at 0X2BAC28
void *D_002BAC28[5] = {(void *)g_classinfoXfm, (void *)16, (void *)17, (void *)0x180, (void *)NewSensor};
