// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB038-0X2BB04C (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoStep[];
extern "C" void NewDancer();

// data-ok: retail's bytes at 0X2BB038
void *g_classinfoDancer[5] = {(void *)g_classinfoStep, (void *)68, (void *)69, (void *)0x410, (void *)NewDancer};
