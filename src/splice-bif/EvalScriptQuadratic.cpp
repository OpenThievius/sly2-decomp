/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "cref.h"
#include "clq.h"
struct CFrame;
extern "C" CRef CRef_RefCoerceF32(CRef *);

// Script built-in: the value of the quadratic arguments[0] at arguments[1].
extern "C" CRef *EvalScriptQuadratic(CRef *result, int count, CRef *arguments, CFrame *frame)
{
    CLQ *quadratic = arguments[0].m_tag.m_pclq;
    CRef at = CRef_RefCoerceF32(&arguments[1]);
    result->m_tag.m_g = quadratic->g0 + at.m_tag.m_g * (quadratic->g1 + at.m_tag.m_g * quadratic->g2);
    result->m_tagk = TAGK_F32;
    return result;
}
