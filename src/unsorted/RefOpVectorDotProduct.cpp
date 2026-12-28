// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct CFrame;

extern "C" CRef *RefOpVectorDotProduct(CRef *prefReturn, int carg, CRef *aref, CFrame *pframe)
{
    QW first = *(QW *)aref[0].m_tag.m_pvector;
    QW second = *(QW *)aref[1].m_tag.m_pvector;
    prefReturn->m_tagk = TAGK_F32;
    StoreLaneXWord(&prefReturn->m_tag.m_g, DotProduct(first, second));
    return prefReturn;
}
