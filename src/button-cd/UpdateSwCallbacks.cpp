#include "sly2.h"
#include "clock.h"
#include "types.h"
#include "cref.h"
#include "timedcall.h"
#include "bytes8.h"
#ifdef __mips__
struct OBJ { virtual void v0(); int pad; };
typedef void (OBJ::*PMF)(int);
struct CB { OBJ *plo; BYTES8 pmf; int nArg; CB *pnext; };
#else
#include "swcb.h"
#endif
#include "sw.h"
struct CFrame { int refs; };
struct OWNER { CFrame *pframe; };
extern "C" {
int FIsSlEmpty(void *);
struct SL;
void ClearSl(SL *psl);
void FreeSlotheapPv(SLOTHEAP *, void *);
void RemoveSlEntry(SL *list, void *entry);
CFrame *PframeNew(void);
void func_00257058(CFrame **, CFrame *);
void EvalScriptCall(void *, CPair *, CFrame *, CRef *);
void CFrame_DeletingDestructor(CFrame *pframe, unsigned grf);
void CPairPtr_Destructor(CPair **, int);
void CRef_Destruct(CRef *);
struct PAIRNODE;
void UnlinkPairNode(PAIRNODE *node);
extern SLOTHEAP B_004520A8;
}
struct CFramePtr {
    CFrame *pframe;
    CFramePtr() {}
    CFramePtr(const CFramePtr &);
    ~CFramePtr()
    {
        CFrame *pframeOld = pframe;
        if (pframeOld != 0) {
            if (--pframeOld->refs == 0)
                CFrame_DeletingDestructor(pframeOld, 3);
        }
    }
};
extern "C" void UpdateSwCallbacks(SW *psw)
{
    while (!FIsSlEmpty(&psw->pcbFirst)) {
        CB *pcb = psw->pcbFirst;
        ClearSl((SL *)&psw->pcbFirst);
        while (pcb != 0) {
#ifdef __mips__
            PMF pmf;
            *(BYTES8 *)&pmf = pcb->pmf;
            (pcb->plo->*pmf)(pcb->nArg);
#else
            /* the entry holds the whole PMF (swcb.h); a virtual member (index not -1) needs retail's vtable records */
            if (pcb->pmf.index != -1)
                __builtin_trap();
            ((void (*)(void *, int))pcb->pmf.pfn_or_delta2.pfn)((char *)pcb->plo + pcb->pmf.delta, pcb->nArg);
#endif
            CB *pnext = pcb->pnext;
            FreeSlotheapPv(&psw->slotheapCb, pcb);
            pcb = pnext;
        }
    }
    for (;;) {
        TIMEDCALL *pcall = psw->ptimedcallFirst;
        if (pcall == 0 || g_2dded0.t < pcall->tFire)
            break;
        OWNER *powner = (OWNER *)pcall->powner;
        pcall->idCall = -1;
        if (powner != 0) {
            EvalScriptCall(powner, pcall->ppair, powner->pframe, 0);
        } else {
            CFramePtr frame;
            func_00257058(&frame.pframe, PframeNew());
            EvalScriptCall(psw, pcall->ppair, frame.pframe, 0);
        }
        RemoveSlEntry((SL *)&psw->ptimedcallFirst, pcall);
        CPair *ppair = pcall->ppair;
        if (--ppair->cref == 0 && ppair != 0) {
            CPairPtr_Destructor(&ppair->next, 2);
            CRef_Destruct(&ppair->ref);
            UnlinkPairNode((PAIRNODE *)ppair);
            FreeSlotheapPv(&B_004520A8, ppair);
        }
        FreeSlotheapPv(&psw->slotheapTimedcall, pcall);
    }
}
