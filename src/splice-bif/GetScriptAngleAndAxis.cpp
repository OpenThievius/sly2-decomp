// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "pairhandle.h"
struct CFrame;
extern "C" {
CPair *PpairNew(void);
CRef *SetF32__4CReff(CRef *, float);
CRef *ConstructScriptValueChain(CRef *, CPair *);
float ComputeAngleBetweenVectors(QW first, QW second, QW *normal);
}

// Script built-in: a list of two, the angle between two vectors in radians and the unit vector it turns about.
extern "C" CRef *GetScriptAngleAndAxis(CRef *result, int count, CRef *arguments, CFrame *frame)
{
    PairHandle list(PpairNew());
    CPair *first = list.p;
    CPair *second = PpairNew();
    PairHandle_Assign(&first->next, second);
    CRef *normal = &list.p->next->ref;
    normal->Decref();
    normal->SetTag(TAGK_Vector);
    SetF32__4CReff(&list.p->ref, ComputeAngleBetweenVectors(*(QW *)arguments[0].m_tag.m_pvector, *(QW *)arguments[1].m_tag.m_pvector,
                                                                 (QW *)normal->m_tag.m_pvector));
    ConstructScriptValueChain(result, list.p);
    return result;
}
