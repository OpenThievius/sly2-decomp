// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2DB338-0X2DB378 (piece data/alo-missile_2db338), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern "C" void func_0012CED8();
extern "C" void func_0012CF20();
extern "C" void func_0012CF28();
extern "C" void GetActDofPositionGoal();
extern "C" void func_0021C820();
extern "C" void ActivateActSegNode();

// data-ok: retail's bytes at 0X2DB338
void *D_002DB338[16] = {0, 0, 0, (void *)ActivateActSegNode, 0, (void *)func_0012CED8, 0, (void *)func_0012CF20, 0, (void *)func_0012CF28, 0, (void *)GetActDofPositionGoal, 0, (void *)func_0021C820, 0, 0};
