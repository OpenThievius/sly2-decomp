// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB3A8-0X2BB3BC (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoLo[];
extern "C" void NewLaunch();

// data-ok: retail's bytes at 0X2BB3A8
void *g_classinfoLaunch[5] = {(void *)g_classinfoLo, (void *)112, (void *)113, (void *)192, (void *)NewLaunch};
