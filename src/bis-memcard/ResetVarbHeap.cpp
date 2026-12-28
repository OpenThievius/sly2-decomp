// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "sw.h"
extern "C" {
void ResetSlotheap(SLOTHEAP *);
extern void *B_002DD290;
extern s32 B_002DD294;
extern void *B_002DD298;
extern void *B_002DD29C;

void ResetVarbHeap(void)
{
    B_002DD290 = 0;
    B_002DD298 = 0;
    B_002DD29C = 0;
    B_002DD294 = 0;
    ResetSlotheap(&g_slotheapVarb);
}
}
