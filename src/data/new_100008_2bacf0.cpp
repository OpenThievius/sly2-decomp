// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BACF0-0X2BAD04 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoVolume[];
extern "C" void NewWarp();

// data-ok: retail's bytes at 0X2BACF0
void *g_classinfoWarp[5] = {(void *)g_classinfoVolume, (void *)26, (void *)27, (void *)0x190, (void *)NewWarp};
