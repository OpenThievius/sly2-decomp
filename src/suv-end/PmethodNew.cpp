// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "sly2.h"
#include "sw.h"
struct GNODE;
extern SW g_sw;
extern "C" {
struct Gc;
void CGc_Collect(Gc *gc);
GNODE *LinkNewMethodNode(GNODE *pnode);
extern void *g_apchunkMethod[];
extern unsigned g_2dd2d4;
extern char g_2dd598;
void *PmethodNew(void)
{
    if (!g_slotheapMethod.pslotFree) {
        if (!g_sw.fRootFrame || g_2dd2d4 >= 4) CGc_Collect((Gc *)&g_2dd598);
        if (!g_slotheapMethod.pslotFree) {
            void *chunk = PvAllocSlotheapImpl(&g_slotheapMethod);
            if (g_2dd2d4) FreeSlotheapPv(&g_slotheapMethod, chunk);
            g_apchunkMethod[g_2dd2d4++] = chunk;
        }
    }
    GNODE *pmethod = (GNODE *)PvAllocSlotheapImpl(&g_slotheapMethod);
    LinkNewMethodNode(pmethod);
    return pmethod;
}
}
