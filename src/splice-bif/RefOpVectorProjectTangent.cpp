// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct CFrame;
extern "C" CRef *CRef_ConstructVectorValue(CRef *, QW);

extern "C" CRef RefOpVectorProjectTangent(int carg, CRef *aref, CFrame *pframe)
{
    CRef refResult;
    QW first = *(QW *)aref[0].m_tag.m_pvector;
    QW second = *(QW *)aref[1].m_tag.m_pvector;
    QW dot = DotProduct(first, second);
    CRef_ConstructVectorValue(&refResult, VectorSub(first, VectorScaleX(second, dot)));
    return refResult;
}
