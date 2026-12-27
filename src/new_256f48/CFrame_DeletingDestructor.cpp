// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "splicenodes.h"
#include "sidebag.h"
struct SLOTHEAP;
void FreeSlotheapPv(SLOTHEAP *pslotheap, void *pv);
extern "C" {
void UnlinkVarbNode(VARB *);
void UnlinkFrameNode(CFrame *);
void func_002572E0(struct CFrame **ppframe, s32 flags);
extern SLOTHEAP B_004520D0;
extern SLOTHEAP B_004520F8;
}
extern "C" void CFrame_DeletingDestructor(CFrame *pframe, unsigned grf)
{
    VARB *pvarb = pframe->pvarb;
    if (pvarb != 0) {
        if (--pvarb->node.cref == 0) {
            VarbPtr_Destructor(&pvarb->pvarbNext, 2);
            pvarb->ref.Decref();
            UnlinkVarbNode(pvarb);
            FreeSlotheapPv(&B_004520D0, pvarb);
        }
    }
    CFrame **ppframeBegin = pframe->apframeParent;
    if (ppframeBegin != 0) {
        CFrame **ppframe = ppframeBegin + 4;
        while (ppframeBegin != ppframe)
            func_002572E0(--ppframe, 0);
    }
    UnlinkFrameNode(pframe);
    if (grf & 1)
        FreeSlotheapPv(&B_004520F8, pframe);
}
