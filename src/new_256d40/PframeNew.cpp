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
extern void *g_apchunkFrame[];
extern unsigned g_cchunkFrame;
extern char g_2dd598;
/* A new, empty Splice frame. With no free slot it first collects garbage (in a root frame only once g_apchunkFrame holds 4); if there
   is still none, it takes a slot, records it there and, unless it is the first, frees it again. */
void *PframeNew(void)
{
    if (!g_slotheapFrame.pslotFree) {
        if (!g_sw.fRootFrame || g_cchunkFrame >= 4)
            CGc_Collect((Gc *)&g_2dd598);
        if (!g_slotheapFrame.pslotFree) {
            void *slot = PvAllocSlotheapImpl(&g_slotheapFrame);
            if (g_cchunkFrame)
                FreeSlotheapPv(&g_slotheapFrame, slot);
            g_apchunkFrame[g_cchunkFrame++] = slot;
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
