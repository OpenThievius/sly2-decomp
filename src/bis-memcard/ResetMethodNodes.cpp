// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "sw.h"
extern "C" {
void ResetSlotheap(SLOTHEAP *);
extern void *B_002DD2D0;
extern s32 g_2dd2d4;
extern void *B_002DD2D8;
extern void *B_002DD2DC;

void ResetMethodNodes(void) {
    B_002DD2D0 = 0;
    B_002DD2D8 = 0;
    B_002DD2DC = 0;
    g_2dd2d4 = 0;
    ResetSlotheap(&g_slotheapMethod);
}
}
