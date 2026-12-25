// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "lm.h"
struct CFrame;
extern "C" CRef CRef_RefCoerceF32(CRef *);

// Script built-in: a range from its minimum and maximum.
extern "C" CRef MakeScriptFloatPair(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    result.SetTag(TAGK_Lm);
    float *limits = result.m_tag.m_plm->ag;
    for (int index = 0; index < 2; index++) {
        limits[index] = CRef_RefCoerceF32(&arguments[index]).m_tag.m_g;
    }
    return result;
}
