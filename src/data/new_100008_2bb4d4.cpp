// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB4D4-0X2BB4E8 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoBlot[];
extern "C" void NewPromptBlot();

// data-ok: retail's bytes at 0X2BB4D4
void *g_classinfoPromptBlot[5] = {(void *)g_classinfoBlot, (void *)127, (void *)128, (void *)0x120, (void *)NewPromptBlot};
