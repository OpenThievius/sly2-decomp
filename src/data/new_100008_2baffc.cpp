// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BAFFC-0X2BB010 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoStepguard[];
extern "C" void func_001119A8();

// data-ok: retail's bytes at 0X2BAFFC
void *D_002BAFFC[5] = {(void *)g_classinfoStepguard, (void *)65, (void *)66, (void *)0x1010, (void *)func_001119A8};
