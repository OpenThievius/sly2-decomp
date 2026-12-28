// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "sly2.h"
#include "sw.h"
extern SW g_sw;
extern "C" {
struct Gc;
void CGc_Collect(Gc *gc);
void *func_002560C8(void *);
extern void *B_00452160[];
extern unsigned g_2dd2d4;
extern char g_2dd598;
void *PmethodNew(void)
{
    if (!g_slotheapMethod.pslotFree) {
        if (!g_sw.fRootFrame || g_2dd2d4 >= 4) CGc_Collect((Gc *)&g_2dd598);
        if (!g_slotheapMethod.pslotFree) {
            void *chunk = PvAllocSlotheapImpl(&g_slotheapMethod);
            if (g_2dd2d4) FreeSlotheapPv(&g_slotheapMethod, chunk);
            B_00452160[g_2dd2d4++] = chunk;
        }
    }
    void *pmethod = PvAllocSlotheapImpl(&g_slotheapMethod);
    func_002560C8(pmethod);
    return pmethod;
}
}
