// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB3E4-0X2BB3F8 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoLo[];
extern "C" void NewOscillator();

// data-ok: retail's bytes at 0X2BB3E4
void *g_classinfoOscillator[5] = {(void *)g_classinfoLo, (void *)115, (void *)116, (void *)0x900, (void *)NewOscillator};
