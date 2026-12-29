// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB088-0X2BB09C (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoSoHit[];
extern "C" void NewMount();

// data-ok: retail's bytes at 0X2BB088
void *g_classinfoMount[5] = {(void *)g_classinfoSoHit, (void *)72, (void *)73, (void *)0x2b0, (void *)NewMount};
