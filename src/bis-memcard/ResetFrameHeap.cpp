// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "sw.h"
extern "C" {
void ResetSlotheap(SLOTHEAP *);
extern void *B_002DD2A0;
extern s32 B_002DD2A4;
extern void *B_002DD2A8;
extern void *B_002DD2AC;

void ResetFrameHeap(void) {
    B_002DD2A0 = 0;
    B_002DD2A8 = 0;
    B_002DD2AC = 0;
    B_002DD2A4 = 0;
    ResetSlotheap(&g_slotheapFrame);
}
}
