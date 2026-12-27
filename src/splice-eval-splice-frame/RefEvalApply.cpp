#include "cref.h"
#include "crefhelpers.h"
#include "timedcall.h"
#include "pairhandle.h"
#include "splicenodes.h"
#include "splicetokens.h"
struct ListRef : NilRef {
    void SetEmptyList() { Decref(); SetTag((TAGK)SCRIPTTOKEN_EmptyList); }
};
extern "C" {
void CFrame_DeletingDestructor(CFrame *, int);
CPair *PpairNew(void);
void func_00257058(CFrame **, CFrame *);
CRef *SetScriptValueChain(CRef *, CPair *);
CFrame *PframeNew(void);
void bevy_splice_frame_set_parent(CFrame *, CFrame *);
}
struct FrameHandle {
    CFrame *p;
    FrameHandle(CFrame *frame) { func_00257058(&p, frame); }
    FrameHandle(const FrameHandle &);
    ~FrameHandle()
    {
        CFrame *held = p;
        if (held) {
            if (--held->node.cref == 0)
                CFrame_DeletingDestructor(held, 3);
        }
    }
};
// a built-in function: its code, how many arguments it requires and whether it takes more
struct BIFENTRY { CRef (*pfn)(int, CRef *, CFrame *); int crefReq; int fVarArg; };
typedef CRef (*METHODFUNCTION)(BASIC *, int, CRef *);
extern "C" {
CRef RefEval(CPair *, CFrame *);
CRef RefEvalProcBody(CProc *, CFrame *);
CRef CFrame_RefAddBinding(CFrame *, int, CRef *);
extern BIFENTRY D_002BBB90[];
}

extern "C" CRef RefEvalApply(CPair *ppair, CFrame *pframe)
{
    ListRef result;
    BIFENTRY *pentry = 0;
    CProc *pproc = 0;
    CMethod *pmethod = 0;
    CPair *ppairCall = ppair->ref.m_tag.m_ppair;
    CRef refFunction = RefEval(ppairCall, pframe);
    int crefReq;
    int fVarArg;
    if (refFunction.m_tagk == TAGK_Bifk) {
        pentry = &D_002BBB90[refFunction.m_tag.m_bifk];
        crefReq = pentry->crefReq;
        fVarArg = pentry->fVarArg;
    } else if (refFunction.m_tagk == TAGK_Method) {
        pmethod = refFunction.m_tag.m_pmethod;
        fVarArg = 0;
        crefReq = pmethod->cArg;
    } else {
        pproc = refFunction.m_tag.m_pproc;
        crefReq = pproc->crefReq;
        fVarArg = pproc->fVarArg;
    }
    int cformal = crefReq + (fVarArg != 0);
    ListRef aref[32];
    CPair *ppairNext = ppairCall->next;
    int cref = crefReq;
    int iref;
    for (iref = 0; iref < crefReq; iref++) {
        static_cast<CRef &>(result) = RefEval(ppairNext, pframe);
        static_cast<CRef &>(aref[iref]) = result;
        ppairNext = ppairNext->next;
    }
    if (fVarArg) {
        PairHandle ppairRest(ppairNext);
        PairHandle ppairLast;
        PairHandle ppairFirst;
        ppairLast.p = 0;
        ppairFirst.p = 0;
        while (ppairRest.p) {
            PairHandle ppairItem(PpairNew());
            ppairItem.p->ref = RefEval(ppairRest.p, pframe);
            if (ppairLast.p) {
                PairHandle_Assign(&ppairLast.p->next, ppairItem.p);
                PairHandle_Assign(&ppairLast.p, ppairItem.p);
            } else {
                PairHandle_Assign(&ppairLast.p, ppairItem.p);
                PairHandle_Assign(&ppairFirst.p, ppairLast.p);
            }
            cref++;
            ppairRest = ppairRest.p->next;
        }
        if (ppairFirst.p) {
            SetScriptValueChain(&aref[iref], ppairFirst.p);
        } else {
            aref[iref].SetEmptyList();
        }
    }
    switch (refFunction.m_tagk) {
    case TAGK_Bifk:
        static_cast<CRef &>(result) = pentry->pfn(cref, aref, pframe);
        break;
    case TAGK_Proc: {
        FrameHandle frame(PframeNew());
        bevy_splice_frame_set_parent(frame.p, pproc->pframe);
        ppairNext = pproc->ppairFormals;
        for (iref = 0; iref < cformal; iref++) {
            if (ppairNext->ref.m_tagk == SCRIPTTOKEN_Rest)
                ppairNext = ppairNext->next;
            CRef refBinding = CFrame_RefAddBinding(frame.p, ppairNext->ref.m_tag.m_symid, &aref[iref]);
            ppairNext = ppairNext->next;
        }
        static_cast<CRef &>(result) = RefEvalProcBody(pproc, frame.p);
        break;
    }
    case TAGK_Method:
        static_cast<CRef &>(result) = ((METHODFUNCTION)pmethod->pfnMethod)(pmethod->pbasic, cref, aref);
        break;
    }
    return result;
}
