// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
struct CFrame;
extern "C" CRef CRef_RefCoerceF32(CRef *);

// Script built-in: a smoothing block (what GSmooth takes) from its three numbers.
extern "C" CRef MakeScriptFloatTriple(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    result.SetTag(TAGK_Smp);
    float *parameters = (float *)result.m_tag.m_psmp;
    for (int index = 0; index < 3; index++) {
        parameters[index] = CRef_RefCoerceF32(&arguments[index]).m_tag.m_g;
    }
    return result;
}
