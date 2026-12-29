// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "cref.h"
#include "splicenodes.h"
#include "sidebag.h"
extern "C" {
void UnlinkVarbNode(VARB *);
void UnlinkFrameNode(CFrame *);
void ReleaseCFramePtr(struct CFrame **ppframe, s32 flags);
}
extern "C" void CFrame_DeletingDestructor(CFrame *pframe, unsigned grf)
{
    VARB *pvarb = pframe->pvarb;
    if (pvarb != 0) {
        if (--pvarb->node.cref == 0) {
            VarbPtr_Destructor(&pvarb->pvarbNext, 2);
            pvarb->ref.Decref();
            UnlinkVarbNode(pvarb);
            FreeSlotheapPv(&g_slotheapVarb, pvarb);
        }
    }
    CFrame **ppframeBegin = pframe->apframeParent;
    if (ppframeBegin != 0) {
        CFrame **ppframe = ppframeBegin + 4;
        while (ppframeBegin != ppframe)
            ReleaseCFramePtr(--ppframe, 0);
    }
    UnlinkFrameNode(pframe);
    if (grf & 1)
        FreeSlotheapPv(&g_slotheapFrame, pframe);
}
