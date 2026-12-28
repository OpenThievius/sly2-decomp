// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "sw.h"

extern "C" {
void ResetSlotheap(SLOTHEAP *);
extern void *B_002DD2C0;
extern unsigned B_002DD2C4;
extern void *B_002DD2C8;
extern void *B_002DD2CC;
}

extern "C" void ResetSidebagHeap()
{
    B_002DD2C0 = 0;
    B_002DD2C8 = 0;
    B_002DD2CC = 0;
    B_002DD2C4 = 0;
    ResetSlotheap(&g_slotheapSidebag);
}
