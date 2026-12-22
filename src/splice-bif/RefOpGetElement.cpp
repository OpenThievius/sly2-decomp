// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "timedcall.h"
#include "goals.h"
struct CFrame;
extern "C" {
CRef *SetF32__4CReff(CRef *, float);
CRef *CRef_SetVectorPtr(CRef *, VECTOR *);
}
extern "C" CRef RefOpGetElement(int carg, CRef *aref, CFrame *pframe)
{
    CRef refElement;
    refElement.m_tagk = TAGK_Nil;
    CPair *ppair = aref[1].m_tag.m_ppair;
    switch (aref[0].m_tagk) {
    case TAGK_Matrix: {
        int irow = ppair->ref.m_tag.m_n;
        if (carg == 2) {
            CRef_SetVectorPtr(&refElement, (VECTOR *)&aref[0].m_tag.m_pmatrix->row[irow]);
        } else {
            ppair = ppair->next;
            SetF32__4CReff(&refElement, ((VECTORQW *)aref[0].m_tag.m_pmatrix)[irow].f[ppair->ref.m_tag.m_n]);
        }
        break;
    }
    case TAGK_Vector:
    case TAGK_Clq:
    case TAGK_Lm: {
        SetF32__4CReff(&refElement, ((VECTORQW *)aref[0].m_tag.m_pvector)->f[ppair->ref.m_tag.m_n]);
        break;
    }
    case TAGK_Smp: {
        float *pg = &((float *)aref[0].m_tag.m_psmp)[ppair->ref.m_tag.m_n];
        SetF32__4CReff(&refElement, *pg);
        break;
    }
    }
    return refElement;
}
