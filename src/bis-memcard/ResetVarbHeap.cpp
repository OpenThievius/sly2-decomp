// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "sw.h"
extern "C" {
void ResetSlotheap(SLOTHEAP *);
extern void *g_pvarbFirst;
extern s32 g_cchunkVarb;
extern void *g_pvarbMark;
extern void *g_pvarbRoot;

void ResetVarbHeap(void)
{
    g_pvarbFirst = 0;
    g_pvarbMark = 0;
    g_pvarbRoot = 0;
    g_cchunkVarb = 0;
    ResetSlotheap(&g_slotheapVarb);
}
}
