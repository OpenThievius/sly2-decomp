/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "slotheaps.h"
#include "sly2.h"
#include "sw.h"
#include "splicenodes.h"
extern SW g_sw;
extern "C" {
struct Gc;
void CGc_Collect(Gc *gc);
void *InitFrameNode(void *);
extern void *B_004520E8[];
extern unsigned B_002DD2A4;
extern char g_2dd598;
/* A new, empty Splice frame. With no free slot it first collects garbage (in a root frame only once B_004520E8 holds 4); if there
   is still none, it takes a slot, records it there and, unless it is the first, frees it again. */
void *PframeNew(void)
{
    if (!g_slotheapFrame.pslotFree) {
        if (!g_sw.fRootFrame || B_002DD2A4 >= 4)
            CGc_Collect((Gc *)&g_2dd598);
        if (!g_slotheapFrame.pslotFree) {
            void *slot = PvAllocSlotheapImpl(&g_slotheapFrame);
            if (B_002DD2A4)
                FreeSlotheapPv(&g_slotheapFrame, slot);
            B_004520E8[B_002DD2A4++] = slot;
        }
    }
    CFrame *pframe = (CFrame *)PvAllocSlotheapImpl(&g_slotheapFrame);
    InitFrameNode(pframe);
    CFrame **ppframeParent = pframe->apframeParent;
    int iframe = 4;
    while (iframe--)
        *ppframeParent++ = 0;
    pframe->pvarb = 0;
    return pframe;
}
}
