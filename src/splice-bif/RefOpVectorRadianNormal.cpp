// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "pairhandle.h"
struct CFrame;
extern "C" {
CPair *PpairNew(void);
CRef *SetF32__4CReff(CRef *, float);
CRef *CRef_ConstructPair(CRef *, CPair *);
float RadBetweenVectors__FP6VECTORN20(QW a, QW b, QW *normal);
}
extern "C" CRef *RefOpVectorRadianNormal(CRef *pref, int carg, CRef *aref, CFrame *pframe)
{
    PairHandle h(PpairNew());
    CPair *pp = h.p;
    CPair *pnew = PpairNew();
    PairHandle_Assign(&pp->next, pnew);
    CRef *pnormal = &h.p->next->ref;
    pnormal->Decref();
    pnormal->SetTag(TAGK_Vector);
    SetF32__4CReff(&h.p->ref, RadBetweenVectors__FP6VECTORN20(*(QW *)aref[0].m_tag.m_pvector, *(QW *)aref[1].m_tag.m_pvector, (QW *)pnormal->m_tag.m_pvector));
    CRef_ConstructPair(pref, h.p);
    return pref;
}
