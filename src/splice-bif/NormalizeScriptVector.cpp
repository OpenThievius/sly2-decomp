// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "splicebuiltins.h"
#include "timedcall.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" {
CRef *ConstructScriptValueVector(CRef *self, struct VECTOR *vector);
extern QW g_2a2dd0; /* the zero vector */
}

#define SHORTEST_NORMALIZED_LENGTH 0.0001f

// Script built-in: a vector scaled to length 1. One too short to normalize gives the vector arguments[1] lists, or zero when that list is empty.
extern "C" CRef NormalizeScriptVector(int count, CRef *arguments)
{
    CRef result;
    ConstructScriptValueVector(&result, arguments[0].m_tag.m_pvector);
    if (arguments[1].m_tagk == SCRIPT_TAG_EMPTY_LIST) {
        QW *fallback = &g_2a2dd0;
        QW vector = VectorFromQuad(*(QW *)result.m_tag.m_pvector);
        QW length = SqrtX(SquaredLength(vector));
        if (LaneX(length) < SHORTEST_NORMALIZED_LENGTH)
            *(QW *)result.m_tag.m_pvector = *fallback;
        else
            *(QW *)result.m_tag.m_pvector = ScaleByReciprocalX(vector, length);
    } else {
        VECTOR *fallback = arguments[1].m_tag.m_ppair->ref.m_tag.m_pvector;
        QW vector = *(QW *)result.m_tag.m_pvector;
        QW length = SqrtX(SquaredLength(vector));
        if (LaneX(length) < SHORTEST_NORMALIZED_LENGTH)
            *(QW *)result.m_tag.m_pvector = *(QW *)fallback;
        else
            *(QW *)result.m_tag.m_pvector = ScaleByReciprocalX(vector, length);
    }
    return result;
}
