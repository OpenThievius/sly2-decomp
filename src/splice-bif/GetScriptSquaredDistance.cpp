// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "splicebuiltins.h"
#include "timedcall.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct CFrame;
extern "C" QW g_2a2dd0; /* the zero vector */

static inline float SquaredDistanceBetween(QW first, QW second)
{
    return FloatFromWord(VectorWordX(SquaredLength(VectorSub(first, second))));
}

// Script built-in: the squared distance between two points; with one point (arguments[1] an empty list), its squared distance from the origin.
extern "C" CRef GetScriptSquaredDistance(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    result.m_tagk = TAGK_Nil;
    if (arguments[1].m_tagk == SCRIPT_TAG_EMPTY_LIST) {
        QW first = *(QW *)arguments[0].m_tag.m_pvector;
        result.SetF32(SquaredDistanceBetween(first, g_2a2dd0));
    } else {
        CPair *second = arguments[1].m_tag.m_ppair;
        QW first = *(QW *)arguments[0].m_tag.m_pvector;
        result.SetF32(SquaredDistanceBetween(first, *(QW *)second->ref.m_tag.m_pvector));
    }
    return result;
}
