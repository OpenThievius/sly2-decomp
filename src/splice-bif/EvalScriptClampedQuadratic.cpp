// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "clq.h"
struct CFrame;
extern "C" CRef CRef_RefCoerceF32(CRef *);

// Script built-in: the value of the quadratic arguments[0] at arguments[2], clamped to the range arguments[1].
extern "C" CRef *EvalScriptClampedQuadratic(CRef *result, int count, CRef *arguments, CFrame *frame)
{
    const CLQ *quadratic = arguments[0].m_tag.m_pclq;
    const LM *range = arguments[1].m_tag.m_plm;
    CRef at = CRef_RefCoerceF32(&arguments[2]);
    float value = quadratic->g0 + at.m_tag.m_g * (quadratic->g1 + at.m_tag.m_g * quadratic->g2);
    float minimum = range->gMin;
    float maximum = range->gMax;
    if (value < minimum)
        value = minimum;
    else if (maximum < value)
        value = maximum;
    result->m_tag.m_g = value;
    result->m_tagk = TAGK_F32;
    return result;
}
