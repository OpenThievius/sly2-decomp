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
extern void *g_apchunkProc[];
extern unsigned g_cchunkProc;
extern char g_2dd598;
CProc *PprocNew(void)
{
    if (!g_slotheapProc.pslotFree) {
        if (!g_sw.fRootFrame || g_cchunkProc >= 4) CGc_Collect((Gc *)&g_2dd598);
        if (!g_slotheapProc.pslotFree) {
            void *chunk = PvAllocSlotheapImpl(&g_slotheapProc);
            if (g_cchunkProc) FreeSlotheapPv(&g_slotheapProc, chunk);
            g_apchunkProc[g_cchunkProc++] = chunk;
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
