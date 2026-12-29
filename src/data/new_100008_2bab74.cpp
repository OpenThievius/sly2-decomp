// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BAB74-0X2BAB88 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoClonePool[];
extern "C" void NewClue();

// data-ok: retail's bytes at 0X2BAB74
void *g_classinfoClue[5] = {(void *)g_classinfoClonePool, (void *)7, (void *)8, (void *)0x110, (void *)NewClue};
