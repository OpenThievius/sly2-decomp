#include "sly2.h"
#include "splicenodes.h"
#include "new_256f48_api.h"
extern "C" {
void func_00257038(CProc **h, CProc *p);
void CFramePtr_Assign(void *h, CFrame *f);
void PairHandle_Assign(void *h, CPair *p);
void ConstructScriptValueFunction(CRef *r, CProc *p);
void CProc_DeletingDestructor(CProc *p, int f);
}
CRef *RefEvalLambda(CRef *ret, CPair *pair, CFrame *frame)
{
    CPair *formals = pair->ref.m_tag.m_ppair->next;
    CPair *code = formals->next;
    CProc *h;
    func_00257038(&h, PprocNew());
    CFramePtr_Assign(&h->pframe, frame);
    if (formals->ref.m_tagk == 0)
        PairHandle_Assign(&h->ppairFormals, 0);
    else
        PairHandle_Assign(&h->ppairFormals, formals->ref.m_tag.m_ppair);
    PairHandle_Assign(&h->ppairCode, code);
    int vararg = 0;
    int req = 0;
    CPair *p = h->ppairFormals;
    while (p) {
        if (p->ref.m_tagk == 0x14) { vararg = 1; p = 0; }
        else { p = p->next; req++; }
    }
    h->crefReq = req;
    h->fVarArg = vararg;
    ConstructScriptValueFunction(ret, h);
    CProc *t = h;
    if (t && --t->node.cref == 0)
        CProc_DeletingDestructor(t, 3);
    return ret;
}
