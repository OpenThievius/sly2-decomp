// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "sw.h"
extern "C" {
void ResetSlotheap(SLOTHEAP *);
extern void *g_ppairFirst;
extern s32 g_cchunkPair;
extern void *g_ppairMark;
extern void *g_ppairRoot;

void ResetPairHeap(void) {
    g_ppairFirst = 0;
    g_ppairMark = 0;
    g_ppairRoot = 0;
    g_cchunkPair = 0;
    ResetSlotheap(&g_slotheapPair);
}
}
