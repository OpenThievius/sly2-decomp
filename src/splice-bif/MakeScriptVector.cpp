// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "timedcall.h"
struct CFrame;
extern "C" CRef CRef_RefCoerceF32(CRef *);

// Script built-in: a vector. No argument gives zero, one number all three components, three numbers one each.
extern "C" CRef MakeScriptVector(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    result.SetTag(TAGK_Vector);
    float *components = (float *)result.m_tag.m_pvector;
    CPair *argument;
    if (count > 0) argument = arguments[0].m_tag.m_ppair;
    switch (count) {
    case 0:
        components[2] = 0.0f;
        components[1] = 0.0f;
        components[0] = 0.0f;
        break;
    case 1: {
        CRef number = CRef_RefCoerceF32(&argument->ref);
        float component = number.m_tag.m_g;
        components[2] = component;
        components[1] = component;
        components[0] = component;
        break;
    }
    case 3: {
        for (int index = 0; index < 3; index++) {
            CRef number = CRef_RefCoerceF32(&argument->ref);
            components[index] = number.m_tag.m_g;
            argument = argument->next;
        }
        break;
    }
    }
    return result;
}
