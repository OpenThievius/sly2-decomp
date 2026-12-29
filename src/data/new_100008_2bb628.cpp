// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB628-0X2BB63C (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char D_002BB5B0[];
extern "C" void NewCircler();

// data-ok: retail's bytes at 0X2BB628
void *g_classinfoCircler[5] = {(void *)D_002BB5B0, (void *)144, (void *)145, (void *)96, (void *)NewCircler};
