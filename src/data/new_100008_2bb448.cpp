// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB448-0X2BB45C (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoLo[];
extern "C" void NewGuardAim();

// data-ok: retail's bytes at 0X2BB448
void *g_classinfoGuardAim[5] = {(void *)g_classinfoLo, (void *)120, (void *)121, (void *)208, (void *)NewGuardAim};
