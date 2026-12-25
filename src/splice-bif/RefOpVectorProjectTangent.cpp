// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct CFrame;
extern "C" CRef *CRef_ConstructVectorValue(CRef *, QW);

// Script built-in: the vector arguments[0] without its part along the unit vector arguments[1].
extern "C" CRef RefOpVectorProjectTangent(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    QW vector = *(QW *)arguments[0].m_tag.m_pvector;
    QW normal = *(QW *)arguments[1].m_tag.m_pvector;
    QW dot = DotProduct(vector, normal);
    CRef_ConstructVectorValue(&result, VectorSub(vector, VectorScaleX(normal, dot)));
    return result;
}
