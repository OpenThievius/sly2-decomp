// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
#include "sidebag.h"
extern SW B_003DD490;

/* once a heap has this many chunks, running out of slots starts a collection before another chunk is added */
static const unsigned CCHUNK_BEFORE_COLLECT = 4;

void FreeSlotheapPv(SLOTHEAP *pslotheap, void *pv);
extern "C" {
char *PvAllocSlotheapImpl(SLOTHEAP *pslotheap);
struct Gc;
void CGc_Collect(Gc *gc);
void *InitVarbNode(void *);
extern SLOTHEAP B_004520D0;
extern void *B_004520C0[];
extern unsigned B_002DD294;
extern char g_2dd598;
void *PvarbNew(void)
{
    if (!B_004520D0.pslotFree) {
        if (!B_003DD490.fRootFrame || B_002DD294 >= CCHUNK_BEFORE_COLLECT)
            CGc_Collect((Gc *)&g_2dd598);
        if (!B_004520D0.pslotFree) {
            void *chunk = PvAllocSlotheapImpl(&B_004520D0);
            if (B_002DD294)
                FreeSlotheapPv(&B_004520D0, chunk);
            B_004520C0[B_002DD294++] = chunk;
        }
    }
    VARB *pvarb = (VARB *)PvAllocSlotheapImpl(&B_004520D0);
    InitVarbNode(pvarb);
    pvarb->ref.m_tagk = TAGK_Nil;
    pvarb->pvarbNext = 0;
    return pvarb;
}
}
