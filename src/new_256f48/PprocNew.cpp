// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "sly2.h"
#include "sw.h"
#include "splicenodes.h"
extern SW g_sw;
extern "C" {
struct Gc;
void CGc_Collect(Gc *gc);
GNODE *InitProcNode(GNODE *pnode);
extern void *B_00452110[];
extern unsigned B_002DD2B4;
extern char g_2dd598;
CProc *PprocNew(void)
{
    if (!g_slotheapProc.pslotFree) {
        if (!g_sw.fRootFrame || B_002DD2B4 >= 4) CGc_Collect((Gc *)&g_2dd598);
        if (!g_slotheapProc.pslotFree) {
            void *chunk = PvAllocSlotheapImpl(&g_slotheapProc);
            if (B_002DD2B4) FreeSlotheapPv(&g_slotheapProc, chunk);
            B_00452110[B_002DD2B4++] = chunk;
        }
    }
    CProc *pproc = (CProc *)PvAllocSlotheapImpl(&g_slotheapProc);
    InitProcNode(&pproc->node);
    pproc->pframe = 0;
    pproc->ppairFormals = 0;
    pproc->ppairCode = 0;
    return pproc;
}
}
