// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BAFC0-0X2BAFD4 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoStepguard[];
extern "C" void func_001118E8();

// data-ok: retail's bytes at 0X2BAFC0
void *D_002BAFC0[5] = {(void *)g_classinfoStepguard, (void *)62, (void *)63, (void *)0x1010, (void *)func_001118E8};
