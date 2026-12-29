// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "sly2.h"
#include "sw.h"
#include "sidebag.h"
extern SW g_sw;

/* once a heap has this many chunks, running out of slots starts a collection before another chunk is added */
static const unsigned CCHUNK_BEFORE_COLLECT = 4;

extern "C" {
struct Gc;
void CGc_Collect(Gc *gc);
GNODE *InitSidebagNode(GNODE *pnode);
extern void *g_apchunkSidebag[];
extern unsigned g_cchunkSidebag;
extern char g_2dd598;
void *PsidebagNew(void)
{
    if (!g_slotheapSidebag.pslotFree) {
        if (!g_sw.fRootFrame || g_cchunkSidebag >= CCHUNK_BEFORE_COLLECT)
            CGc_Collect((Gc *)&g_2dd598);
        if (!g_slotheapSidebag.pslotFree) {
            void *chunk = PvAllocSlotheapImpl(&g_slotheapSidebag);
            if (g_cchunkSidebag)
                FreeSlotheapPv(&g_slotheapSidebag, chunk);
            g_apchunkSidebag[g_cchunkSidebag++] = chunk;
        }
    }
    SIDEBAG *psidebag = (SIDEBAG *)PvAllocSlotheapImpl(&g_slotheapSidebag);
    InitSidebagNode((GNODE *)psidebag);
    psidebag->pvarb = 0;
    return psidebag;
}
}
