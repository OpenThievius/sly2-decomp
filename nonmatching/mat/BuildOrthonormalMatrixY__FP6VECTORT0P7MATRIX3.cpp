// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "matrix3q.h"

extern "C" QW GetPerpendicularVector(QW);

extern "C" const QW g_2a2da0;

/* `vector` made unit length, or `fallback` when it is shorter than 0.0001 */
static inline QW NormalizeVectorOr(QW vector, QW fallback)
{
    QW length = SqrtX(DotProduct(vector, vector));
    if (LaneXMoved(length) < 0.0001f)
        return fallback;
    return ScaleByReciprocalX(vector, length);
}

/* the rotation whose row 0 is the unit vector along `forward` (the x axis when it has no length), row 1 the unit vector across `up` and row 0
   (any perpendicular of row 0 when the two are parallel), row 2 their cross product */
extern "C" MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW forward, QW up) return __ret
{
    VECTOR side;
    __ret.row[0] = NormalizeVectorOr(forward, g_2a2da0);
    QW cross = CrossProduct(up, __ret.row[0]);
    __ret.row[1] = cross;
    *(QW *)&side = cross;
    QW length = SqrtX(DotProduct(cross, cross));
    __ret.row[1] = ScaleByReciprocalX(cross, length);
    if (LaneXMoved(length) < 0.0001f)
        __ret.row[1] = GetPerpendicularVector(__ret.row[0]);
    __ret.row[2] = CrossProduct(__ret.row[0], __ret.row[1]);
}
