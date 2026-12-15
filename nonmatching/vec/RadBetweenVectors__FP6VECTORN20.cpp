// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" QW GetPerpendicularVector(QW);
extern "C" float acosf(float);
extern QW g_2a2da0;
extern "C" float RadBetweenVectors__FP6VECTORN20(QW a, QW b, QW *normal)
{
    float lengthA = LaneX(SqrtX(SquaredLength(a)));
    float lengthB = LaneX(SqrtX(SquaredLength(b)));
    if (lengthA < 0.0001f || lengthB < 0.0001f) {
        if (normal)
            *normal = g_2a2da0;
        return 0.0f;
    }
    if (normal) {
        QW cross = CrossProduct(a, b);
        float length = LaneX(SqrtX(SquaredLength(cross)));
        if (length > 1e-8f)
            cross = ScaleByReciprocalX(cross, VectorHolderFromFloat(length).m_q);
        else
            cross = GetPerpendicularVector(a);
        *normal = cross;
    }
    return acosf(LaneXMoved(DotProduct(a, b)) / (lengthA * lengthB));
}
