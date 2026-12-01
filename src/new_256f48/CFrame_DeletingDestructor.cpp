#include "cref.h"
#include "splicenodes.h"
struct SLOTHEAP;
extern "C" {
void VarbPtr_Destructor(VARB **, int);
void UnlinkVarbNode(VARB *);
void UnlinkFrameNode(CFrame *);
void FreeSlotheapPv(SLOTHEAP *, void *);
void func_002572E0(CFrame **, int);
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
    unsigned fFree = grf & 1;
    CFrame **ppframeBegin = pframe->apframeParent;
    if (ppframeBegin != 0) {
        CFrame **ppframe = ppframeBegin + 4;
        if (ppframeBegin != ppframe) {
            do {
                --ppframe;
                func_002572E0(ppframe, 0);
            } while (ppframeBegin != ppframe);
        }
    }
    UnlinkFrameNode(pframe);
    if (fFree != 0)
        FreeSlotheapPv(&B_004520F8, pframe);
}
