// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "pairhandle.h"
struct CFrame;
extern "C" {
CPair *PpairNew(void);
CRef *SetF32__4CReff(CRef *, float);
CRef *CRef_ConstructPair(CRef *, CPair *);
float RadBetweenVectors__FP6VECTORN20(QW first, QW second, QW *normal);
}

// Script built-in: a list of two, the angle between two vectors in radians and the unit vector it turns about.
extern "C" CRef *RefOpVectorRadianNormal(CRef *result, int count, CRef *arguments, CFrame *frame)
{
    PairHandle list(PpairNew());
    CPair *first = list.p;
    CPair *second = PpairNew();
    PairHandle_Assign(&first->next, second);
    CRef *normal = &list.p->next->ref;
    normal->Decref();
    normal->SetTag(TAGK_Vector);
    SetF32__4CReff(&list.p->ref, RadBetweenVectors__FP6VECTORN20(*(QW *)arguments[0].m_tag.m_pvector, *(QW *)arguments[1].m_tag.m_pvector,
                                                                 (QW *)normal->m_tag.m_pvector));
    CRef_ConstructPair(result, list.p);
    return result;
}
