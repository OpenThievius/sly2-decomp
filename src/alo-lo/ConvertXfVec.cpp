// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"
#include "matrix3q.h"
#include "vu0inline.h"
extern "C" QW ConvertXfVec(XF *pxfFrom, XF *pxfTo, QW vec)
{
    if (pxfFrom) {
        const MATRIX3Q *pmatRotation = (const MATRIX3Q *)&pxfFrom->matWorld;
        vec = TransformVector(vec, pmatRotation->row[0], pmatRotation->row[1], pmatRotation->row[2]);
    }
    if (pxfTo) {
        MATRIX3Q matInverse;
        InvertMatrix3(&matInverse, (const MATRIX3Q *)&pxfTo->matWorld);
        vec = TransformVector(vec, matInverse.row[0], matInverse.row[1], matInverse.row[2]);
    }
    return vec;
}
