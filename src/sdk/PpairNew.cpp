// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "sly2.h"
#include "sw.h"
#include "pairnode.h"
#include "timedcall.h"
extern SW g_sw;
extern "C" {
struct Gc;
void CGc_Collect(Gc *gc);
void *LinkNewPairNode(void *);
extern void *B_00452098[];
extern unsigned B_002DD284;
extern char g_2dd598;
CPair *PpairNew(void)
{
    if (!g_slotheapPair.pslotFree) {
        if (!g_sw.fRootFrame || B_002DD284 >= 4) CGc_Collect((Gc *)&g_2dd598);
        if (!g_slotheapPair.pslotFree) {
            void *chunk = PvAllocSlotheapImpl(&g_slotheapPair);
            if (B_002DD284) FreeSlotheapPv(&g_slotheapPair, chunk);
            B_00452098[B_002DD284++] = chunk;
        }
    }
    PAIRNODE *p = (PAIRNODE *)PvAllocSlotheapImpl(&g_slotheapPair);
    LinkNewPairNode(p);
    p->field_0x8 = -1;
    p->field_0x10 = 0;
    return (CPair *)p;
}
}
