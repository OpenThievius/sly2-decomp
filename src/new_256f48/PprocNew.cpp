// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
#include "splicenodes.h"
extern SW B_003DD490;
void FreeSlotheapPv(SLOTHEAP *pslotheap, void *pv);
extern "C" {
char *PvAllocSlotheapImpl(SLOTHEAP *pslotheap);
struct Gc;
void CGc_Collect(Gc *gc);
void *InitProcNode(void *);
extern SLOTHEAP B_00452120;
extern void *B_00452110[];
extern unsigned B_002DD2B4;
extern char g_2dd598;
CProc *PprocNew(void)
{
    if (!B_00452120.pslotFree) {
        if (!B_003DD490.fRootFrame || B_002DD2B4 >= 4) CGc_Collect((Gc *)&g_2dd598);
        if (!B_00452120.pslotFree) {
            void *chunk = PvAllocSlotheapImpl(&B_00452120);
            if (B_002DD2B4) FreeSlotheapPv(&B_00452120, chunk);
            B_00452110[B_002DD2B4++] = chunk;
        }
    }
    CProc *pproc = (CProc *)PvAllocSlotheapImpl(&B_00452120);
    InitProcNode(pproc);
    pproc->pframe = 0;
    pproc->ppairFormals = 0;
    pproc->ppairCode = 0;
    return pproc;
}
}
