// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB420-0X2BB434 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoLo[];
extern "C" void func_001129E0();

// data-ok: retail's bytes at 0X2BB420
void *D_002BB420[5] = {(void *)g_classinfoLo, (void *)118, (void *)119, (void *)96, (void *)func_001129E0};
