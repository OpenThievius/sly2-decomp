// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "sw.h"

extern "C" {
void ResetSlotheap(SLOTHEAP *);
extern void *g_psidebagFirst;
extern unsigned g_cchunkSidebag;
extern void *g_psidebagMark;
extern void *g_psidebagRoot;
}

extern "C" void ResetSidebagHeap()
{
    g_psidebagFirst = 0;
    g_psidebagMark = 0;
    g_psidebagRoot = 0;
    g_cchunkSidebag = 0;
    ResetSlotheap(&g_slotheapSidebag);
}
