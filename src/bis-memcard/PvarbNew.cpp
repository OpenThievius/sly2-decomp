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
GNODE *InitVarbNode(GNODE *pnode);
extern void *g_apchunkVarb[];
extern unsigned g_cchunkVarb;
extern char g_2dd598;
void *PvarbNew(void)
{
    if (!g_slotheapVarb.pslotFree) {
        if (!g_sw.fRootFrame || g_cchunkVarb >= CCHUNK_BEFORE_COLLECT)
            CGc_Collect((Gc *)&g_2dd598);
        if (!g_slotheapVarb.pslotFree) {
            void *chunk = PvAllocSlotheapImpl(&g_slotheapVarb);
            if (g_cchunkVarb)
                FreeSlotheapPv(&g_slotheapVarb, chunk);
            g_apchunkVarb[g_cchunkVarb++] = chunk;
        }
    }
    VARB *pvarb = (VARB *)PvAllocSlotheapImpl(&g_slotheapVarb);
    InitVarbNode((GNODE *)pvarb);
    pvarb->ref.m_tagk = TAGK_Nil;
    pvarb->pvarbNext = 0;
    return pvarb;
}
}
