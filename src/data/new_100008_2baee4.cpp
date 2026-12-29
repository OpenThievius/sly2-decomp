// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BAEE4-0X2BAEF8 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoPo[];
extern "C" void NewStep();

// data-ok: retail's bytes at 0X2BAEE4
void *g_classinfoStep[5] = {(void *)g_classinfoPo, (void *)51, (void *)69, (void *)0x2c0, (void *)NewStep};
