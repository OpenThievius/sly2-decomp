// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"
#include "matrix3q.h"
#include "vu0inline.h"
extern "C" void InvertMatrix3(MATRIX3Q *, const void *);
extern "C" QW ConvertXfVec(XF *from, XF *to, QW vec)
{
    if (from)
        { const MATRIX3Q *rotation = (const MATRIX3Q *)&from->matWorld; vec = TransformVector(vec, rotation->row[0], rotation->row[1], rotation->row[2]); }
    if (to) {
        MATRIX3Q inverse;
        InvertMatrix3(&inverse, &to->matWorld);
        vec = TransformVector(vec, inverse.row[0], inverse.row[1], inverse.row[2]);
    }
    return vec;
}
