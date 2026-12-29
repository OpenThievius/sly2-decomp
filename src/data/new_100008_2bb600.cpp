// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB600-0X2BB614 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char D_002BB5B0[];
extern "C" void NewEyes();

// data-ok: retail's bytes at 0X2BB600
void *g_classinfoEyes[5] = {(void *)D_002BB5B0, (void *)142, (void *)143, (void *)128, (void *)NewEyes};
