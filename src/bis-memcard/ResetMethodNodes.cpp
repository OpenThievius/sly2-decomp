// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "sw.h"
extern "C" {
void ResetSlotheap(SLOTHEAP *);
extern void *g_pmethodFirst;
extern s32 g_2dd2d4;
extern void *g_pmethodMark;
extern void *g_pmethodRoot;

void ResetMethodNodes(void) {
    g_pmethodFirst = 0;
    g_pmethodMark = 0;
    g_pmethodRoot = 0;
    g_2dd2d4 = 0;
    ResetSlotheap(&g_slotheapMethod);
}
}
