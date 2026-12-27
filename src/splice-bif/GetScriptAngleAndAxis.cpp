// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "pairhandle.h"
#include "util_splice_bif_api.h"
struct CFrame;
extern "C" {
CPair *PpairNew(void);
CRef *ConstructScriptValueChain(CRef *, CPair *);
}

// Script built-in: a list of two, the angle between two vectors in radians and the unit vector it turns about.
extern "C" CRef *GetScriptAngleAndAxis(CRef *result, int count, CRef *arguments, CFrame *frame)
{
    PairHandle list(PpairNew());
    CPair *first = list.p;
    CPair *second = PpairNew();
    PairHandle_Assign(&first->next, second);
    CRef *axis = &list.p->next->ref;
    axis->Decref();
    axis->SetTag(TAGK_Vector);
    list.p->ref.SetF32(ComputeAngleBetweenVectors(*(QW *)arguments[0].m_tag.m_pvector, *(QW *)arguments[1].m_tag.m_pvector,
                                                  (QW *)axis->m_tag.m_pvector));
    ConstructScriptValueChain(result, list.p);
    return result;
}
