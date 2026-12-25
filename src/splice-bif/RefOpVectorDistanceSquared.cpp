// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "timedcall.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct CFrame;
extern "C" QW g_2a2dd0; /* the zero vector */

// Script built-in: the squared distance between two points; with one point (arguments[1] an empty list), its squared distance from the origin.
extern "C" CRef RefOpVectorDistanceSquared(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    result.m_tagk = TAGK_Nil;
    if (arguments[1].m_tagk == 0) {
        QW first = *(QW *)arguments[0].m_tag.m_pvector;
        result.SetF32(FloatFromWord(VectorWordX(SquaredLength(VectorSub(first, g_2a2dd0)))));
    } else {
        CPair *second = arguments[1].m_tag.m_ppair;
        QW first = *(QW *)arguments[0].m_tag.m_pvector;
        result.SetF32(FloatFromWord(VectorWordX(SquaredLength(VectorSub(first, *(QW *)second->ref.m_tag.m_pvector)))));
    }
    return result;
}
