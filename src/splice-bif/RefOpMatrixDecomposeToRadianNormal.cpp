#include "sly2.h"
#include "cref.h"
#include "pairhandle.h"
struct CFrame;
struct MATRIX3;
extern "C" {
CPair *PpairNew(void);
CRef *SetF32__4CReff(CRef *, float);
CRef *CRef_ConstructPair(CRef *, CPair *);
}
extern "C" void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3 *, float *, QW *);
extern "C" CRef *RefOpMatrixDecomposeToRadianNormal(CRef *pref, int carg, CRef *aref, CFrame *pframe)
{
    PairHandle h(PpairNew());
    VECTOR angles;
    CPair *pp = h.p;
    CPair *pnew = PpairNew();
    PairHandle_Assign(&pp->next, pnew);
    CRef *pnormal = &h.p->next->ref;
    pnormal->Decref();
    pnormal->SetTag(TAGK_Vector);
    DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR((MATRIX3 *)aref[0].m_tag.m_pmatrix, (float *)&angles, (QW *)pnormal->m_tag.m_pvector);
    SetF32__4CReff(&h.p->ref, angles.x);
    CRef_ConstructPair(pref, h.p);
    return pref;
}
