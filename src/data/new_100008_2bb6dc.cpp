// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB6DC-0X2BB6F0 (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_aclassinfo[];
extern "C" void func_00112FB8();

// data-ok: retail's bytes at 0X2BB6DC
void *D_002BB6DC[5] = {(void *)g_aclassinfo, (void *)153, (void *)154, (void *)176, (void *)func_00112FB8};
