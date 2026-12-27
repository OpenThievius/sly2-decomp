// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
extern SW B_003DD490;
void FreeSlotheapPv(SLOTHEAP *pslotheap, void *pv);
extern "C" {
char *PvAllocSlotheapImpl(SLOTHEAP *pslotheap);
struct Gc;
void CGc_Collect(Gc *gc);
void *func_002560C8(void *);
extern SLOTHEAP B_00452170;
extern void *B_00452160[];
extern unsigned g_2dd2d4;
extern char g_2dd598;
void *PmethodNew(void)
{
    if (!B_00452170.pslotFree) {
        if (!B_003DD490.fRootFrame || g_2dd2d4 >= 4) CGc_Collect((Gc *)&g_2dd598);
        if (!B_00452170.pslotFree) {
            void *chunk = PvAllocSlotheapImpl(&B_00452170);
            if (g_2dd2d4) FreeSlotheapPv(&B_00452170, chunk);
            B_00452160[g_2dd2d4++] = chunk;
        }
    }
    void *pmethod = PvAllocSlotheapImpl(&B_00452170);
    func_002560C8(pmethod);
    return pmethod;
}
}
