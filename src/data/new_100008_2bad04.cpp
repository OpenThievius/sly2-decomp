// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BAD04-0X2BAD18 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoVolume[];
extern "C" void func_00111090();

// data-ok: retail's bytes at 0X2BAD04
void *g_classinfoAttachZone[5] = {(void *)g_classinfoVolume, (void *)27, (void *)28, (void *)0x160, (void *)func_00111090};
