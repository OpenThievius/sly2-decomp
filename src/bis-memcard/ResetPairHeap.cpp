// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "sw.h"
extern "C" {
void ResetSlotheap(SLOTHEAP *);
extern void *B_002DD280;
extern s32 B_002DD284;
extern void *B_002DD288;
extern void *B_002DD28C;

void ResetPairHeap(void) {
    B_002DD280 = 0;
    B_002DD288 = 0;
    B_002DD28C = 0;
    B_002DD284 = 0;
    ResetSlotheap(&g_slotheapPair);
}
}
