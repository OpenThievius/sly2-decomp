#include "sly2.h"
#include "splicenodes.h"
#include "new_256f48_api.h"
#include "splicetokens.h"
extern "C" {
void func_00257038(CProc **, CProc *);
void CFramePtr_Assign(struct CFrame **pptr, struct CFrame *frame);
void PairHandle_Assign(CPair **, CPair *);
struct CRef;
CRef *ConstructScriptValueFunction(CRef *self, CProc *procedure);
void CProc_DeletingDestructor(CProc *, int);
}
CRef *RefEvalLambda(CRef *pref, CPair *ppair, CFrame *pframe)
{
    CPair *ppairFormals = ppair->ref.m_tag.m_ppair->next;
    CPair *ppairCode = ppairFormals->next;
    CProc *pproc;
    func_00257038(&pproc, PprocNew());
    CFramePtr_Assign(&pproc->pframe, pframe);
    if (ppairFormals->ref.m_tagk == SCRIPTTOKEN_EmptyList)
        PairHandle_Assign(&pproc->ppairFormals, 0);
    else
        PairHandle_Assign(&pproc->ppairFormals, ppairFormals->ref.m_tag.m_ppair);
    PairHandle_Assign(&pproc->ppairCode, ppairCode);
    int fVarArg = 0;
    int crefReq = 0;
    CPair *ppairFormal = pproc->ppairFormals;
    while (ppairFormal) {
        if (ppairFormal->ref.m_tagk == SCRIPTTOKEN_Rest) { fVarArg = 1; ppairFormal = 0; }
        else { ppairFormal = ppairFormal->next; crefReq++; }
    }
    pproc->crefReq = crefReq;
    pproc->fVarArg = fVarArg;
    ConstructScriptValueFunction(pref, pproc);
    CProc *pprocHeld = pproc;
    if (pprocHeld && --pprocHeld->node.cref == 0)
        CProc_DeletingDestructor(pprocHeld, 3);
    return pref;
}
