#include "sly2.h"
#include "cref.h"
#include "splicehandles.h"
#include "new_256f48_api.h"
#include "splicetokens.h"
extern "C" {
void func_00257038(CProc **, CProc *);
void CFramePtr_Assign(struct CFrame **pptr, struct CFrame *frame);
void PairHandle_Assign(CPair **, CPair *);
CRef *ConstructScriptValueFunction(CRef *self, CProc *procedure);
}

inline CRef::CRef(CProc *pproc)
{
    ConstructScriptValueFunction(this, pproc);
}

extern "C" CRef RefEvalLambda(CPair *ppair, CFrame *pframe)
{
    CPair *ppairFormals = ppair->ref.m_tag.m_ppair->next;
    CPair *ppairCode = ppairFormals->next;
    PROCPTR pproc;
    func_00257038(&pproc.p, PprocNew());
    CFramePtr_Assign(&pproc.p->pframe, pframe);
    if (ppairFormals->ref.m_tagk == SCRIPTTOKEN_EmptyList)
        PairHandle_Assign(&pproc.p->ppairFormals, 0);
    else
        PairHandle_Assign(&pproc.p->ppairFormals, ppairFormals->ref.m_tag.m_ppair);
    PairHandle_Assign(&pproc.p->ppairCode, ppairCode);
    int fVarArg = 0;
    int crefReq = 0;
    CPair *ppairFormal = pproc.p->ppairFormals;
    while (ppairFormal) {
        if (ppairFormal->ref.m_tagk == SCRIPTTOKEN_Rest) { fVarArg = 1; ppairFormal = 0; }
        else { ppairFormal = ppairFormal->next; crefReq++; }
    }
    pproc.p->crefReq = crefReq;
    pproc.p->fVarArg = fVarArg;
    return CRef(pproc.p);
}
