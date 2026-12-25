// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct CFrame;
extern "C" CRef *CRef_ConstructVectorValue(CRef *, QW);

// Script built-in: the cross product of two vectors.
extern "C" CRef RefOpVectorCrossProduct(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    CRef_ConstructVectorValue(&result, CrossProduct(*(QW *)arguments[0].m_tag.m_pvector, *(QW *)arguments[1].m_tag.m_pvector));
    return result;
}
