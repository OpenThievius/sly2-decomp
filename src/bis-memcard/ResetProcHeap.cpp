// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "sw.h"
extern "C" {
void ResetSlotheap(SLOTHEAP *);
extern void *g_pprocFirst;
extern s32 g_cchunkProc;
extern void *g_pprocMark;
extern void *g_pprocRoot;

void ResetProcHeap(void) {
    g_pprocFirst = 0;
    g_pprocMark = 0;
    g_pprocRoot = 0;
    g_cchunkProc = 0;
    ResetSlotheap(&g_slotheapProc);
}
}
