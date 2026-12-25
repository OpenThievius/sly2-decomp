// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "timedcall.h"
#include "goals.h"
struct CFrame;
extern "C" {
CRef *SetF32__4CReff(CRef *, float);
CRef *SetScriptValueVector(CRef *, VECTOR *);
}

// Script built-in: one element of a vector, quadratic, range, smoothing block or matrix. arguments[1] lists the indexes: a matrix with one gives
// a row, with two (count is not 2) a single float.
extern "C" CRef GetScriptVectorElement(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    result.m_tagk = TAGK_Nil;
    CPair *index = arguments[1].m_tag.m_ppair;
    switch (arguments[0].m_tagk) {
    case TAGK_Matrix: {
        int row = index->ref.m_tag.m_n;
        if (count == 2) {
            SetScriptValueVector(&result, (VECTOR *)&arguments[0].m_tag.m_pmatrix->row[row]);
        } else {
            index = index->next;
            SetF32__4CReff(&result, ((VECTORQW *)arguments[0].m_tag.m_pmatrix)[row].f[index->ref.m_tag.m_n]);
        }
        break;
    }
    case TAGK_Vector:
    case TAGK_Clq:
    case TAGK_Lm: {
        SetF32__4CReff(&result, ((VECTORQW *)arguments[0].m_tag.m_pvector)->f[index->ref.m_tag.m_n]);
        break;
    }
    case TAGK_Smp: {
        float *element = &((float *)arguments[0].m_tag.m_psmp)[index->ref.m_tag.m_n];
        SetF32__4CReff(&result, *element);
        break;
    }
    }
    return result;
}
