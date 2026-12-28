// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BB9D4-0X2BB9E8 (piece data/puffer-slotheap), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern char D_002BB704[];
extern "C" void NewGoalSnapToPoint();

// data-ok: retail's bytes at 0X2BB9D4
void *D_002BB9D4[5] = {(void *)D_002BB704, (void *)191, (void *)192, (void *)80, (void *)NewGoalSnapToPoint};
