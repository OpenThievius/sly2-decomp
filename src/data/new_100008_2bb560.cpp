// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB560-0X2BB574 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_aclassinfo[];

// data-ok: retail's bytes at 0X2BB560
void *D_002BB560[5] = {(void *)g_aclassinfo, (void *)134, (void *)135, (void *)96, 0};
