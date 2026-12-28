// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB0D8-0X2BB0EC (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char D_002BB074[];
extern "C" void NewSwarm();

// data-ok: retail's bytes at 0X2BB0D8
void *D_002BB0D8[5] = {(void *)D_002BB074, (void *)76, (void *)77, (void *)0x2a0, (void *)NewSwarm};
