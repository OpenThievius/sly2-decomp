// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB3F8-0X2BB40C (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char D_002BAB10[];
extern "C" void NewFade();

// data-ok: retail's bytes at 0X2BB3F8
void *D_002BB3F8[5] = {(void *)D_002BAB10, (void *)116, (void *)117, (void *)112, (void *)NewFade};
