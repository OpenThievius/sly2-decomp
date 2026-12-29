// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "sw.h"
extern "C" {
void ResetSlotheap(SLOTHEAP *);
extern void *g_pframeFirst;
extern s32 g_cchunkFrame;
extern void *g_pframeMark;
extern void *g_pframeRoot;

void ResetFrameHeap(void) {
    g_pframeFirst = 0;
    g_pframeMark = 0;
    g_pframeRoot = 0;
    g_cchunkFrame = 0;
    ResetSlotheap(&g_slotheapFrame);
}
}
