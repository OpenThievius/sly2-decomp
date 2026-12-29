// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BAF98-0X2BAFAC (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoStepguard[];
extern "C" void func_00111868();

// data-ok: retail's bytes at 0X2BAF98
void *g_classinfoZoneguard[5] = {(void *)g_classinfoStepguard, (void *)60, (void *)61, (void *)0x10a0, (void *)func_00111868};
