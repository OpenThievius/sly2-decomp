// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2D2E58-0X2D2E98 (piece data/alo-missile_2d2e58), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern "C" void func_0012CED8();
extern "C" void func_0012CF20();
extern "C" void func_0012CF28();
extern "C" void GetActDofPositionGoal();
extern "C" void CloneAct1();
extern "C" void ActivateAct1();

// data-ok: retail's bytes at 0X2D2E58
void *D_002D2E58[16] = {0, 0, 0, (void *)ActivateAct1, 0, (void *)func_0012CED8, 0, (void *)func_0012CF20, 0, (void *)func_0012CF28, 0, (void *)GetActDofPositionGoal, 0, (void *)CloneAct1, 0, 0};
