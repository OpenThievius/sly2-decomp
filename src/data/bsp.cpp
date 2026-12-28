// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .data 0X2BBB10-0X2BBB50 (piece data/bsp), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

#include "bspnode.h"

extern BSPCLASSDATA D_002BBA60;
extern char D_002BBAF0[];

// data-ok: typed from CloneBspc (a leaf's static node: no subtrees, the far plane), retail's bytes at 0X2BBB10
STATICBSPNODE D_002BBB10 = {0, 0, &D_002BBA60.plnFar, {0}};

// data-ok: retail's bytes at 0X2BBB20
void *D_002BBB20[12] = {0, 0, (void *)D_002BBAF0, 0, 0, 0, (void *)0xbf800000, 0, 0, 0, 0, 0};
