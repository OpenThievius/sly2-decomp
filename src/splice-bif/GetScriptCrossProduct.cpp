// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct CFrame;
extern "C" CRef *ConstructScriptValueVectorByValue(CRef *, QW);

// Script built-in: the cross product of two vectors.
extern "C" CRef GetScriptCrossProduct(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    ConstructScriptValueVectorByValue(&result, CrossProduct(*(QW *)arguments[0].m_tag.m_pvector, *(QW *)arguments[1].m_tag.m_pvector));
    return result;
}
