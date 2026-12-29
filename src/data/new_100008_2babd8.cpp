// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BABD8-0X2BABEC (piece data/new_100008), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char g_classinfoCrv[];
extern "C" void func_00110D18();

// data-ok: retail's bytes at 0X2BABD8
void *g_classinfoAttachCrv[5] = {(void *)g_classinfoCrv, (void *)12, (void *)13, (void *)0x1c0, (void *)func_00110D18};
