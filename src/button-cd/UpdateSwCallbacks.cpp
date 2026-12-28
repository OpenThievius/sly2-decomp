#include "slotheaps.h"
#include "sly2.h"
#include "clock.h"
#include "types.h"
#include "cref.h"
#include "timedcall.h"
#include "bytes8.h"
#include "cframeptr.h"
#ifdef __mips__
struct SWCBTARGET { virtual void v0(); int pad; };
typedef void (SWCBTARGET::*PMF)(int);
struct CB { SWCBTARGET *plo; BYTES8 pmf; int nArg; CB *pnext; };
#else
#include "swcb.h"
#endif
#include "sw.h"
struct CALLOWNER { CFrame *pframe; };
extern "C" {
int FIsSlEmpty(void *);
struct SL;
void ClearSl(SL *psl);
void RemoveSlEntry(SL *list, void *entry);
void *PframeNew(void);
void func_00257058(CFrame **, CFrame *);
void EvalScriptCall(void *, CPair *, CFrame *, CRef *);
void CPairPtr_Destructor(CPair **, int);
void CRef_Destruct(CRef *);
void UnlinkPairNode(CPair *ppair);
}
/* a CFramePtr the stack keeps in a 16-byte slot, as the handles of splicehandles.h */
struct FRAMESLOTPTR : CFramePtr {
    FRAMESLOTPTR() {}
    FRAMESLOTPTR(const FRAMESLOTPTR &);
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
        CALLOWNER *powner = (CALLOWNER *)pcall->powner;
        pcall->idCall = -1;
        if (powner != 0) {
            EvalScriptCall(powner, pcall->ppair, powner->pframe, 0);
        } else {
            FRAMESLOTPTR frame;
            func_00257058(&frame.pframe, (CFrame *)PframeNew());
            EvalScriptCall(psw, pcall->ppair, frame.pframe, 0);
        }
        RemoveSlEntry((SL *)&psw->ptimedcallFirst, pcall);
        CPair *ppair = pcall->ppair;
        if (--ppair->cref == 0 && ppair != 0) {
            CPairPtr_Destructor(&ppair->next, 2);
            CRef_Destruct(&ppair->ref);
            UnlinkPairNode(ppair);
            FreeSlotheapPv(&g_slotheapPair, ppair);
        }
        FreeSlotheapPv(&psw->slotheapTimedcall, pcall);
    }
}
