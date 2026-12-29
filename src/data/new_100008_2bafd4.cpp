// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BAFD4-0X2BAFE8 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoStepguard[];
extern "C" void NewPatrolGuard();

// data-ok: retail's bytes at 0X2BAFD4
void *D_002BAFD4[5] = {(void *)g_classinfoStepguard, (void *)63, (void *)64, (void *)0x1020, (void *)NewPatrolGuard};
