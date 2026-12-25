// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
struct CFrame;
extern "C" CRef CRef_RefCoerceF32(CRef *);

// Script built-in: a quadratic from its three coefficients.
extern "C" CRef MakeScriptQuadratic(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    result.SetTag(TAGK_Clq);
    float *coefficients = (float *)result.m_tag.m_pclq;
    for (int index = 0; index < 3; index++) {
        coefficients[index] = CRef_RefCoerceF32(&arguments[index]).m_tag.m_g;
    }
    return result;
}
