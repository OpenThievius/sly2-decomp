// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "matrix3q.h"
#include "vu0inline.h"
extern "C" MATRIX3Q *PmatLoWorld(s32);
extern "C" void *ConvertLoMat(void *out, s32 fromIndex, s32 toIndex, void *source)
{
    const MATRIX3Q *src = (const MATRIX3Q *)source;
    MATRIX3Q converted;
    if (fromIndex) {
        const MATRIX3Q *from = PmatLoWorld(fromIndex);
        converted.row[0] = TransformVector(src->row[0], from->row[0], from->row[1], from->row[2]);
        converted.row[1] = TransformVector(src->row[1], from->row[0], from->row[1], from->row[2]);
        converted.row[2] = TransformVector(src->row[2], from->row[0], from->row[1], from->row[2]);
    } else {
        converted = *src;
    }
    if (toIndex) {
        MATRIX3Q inverse;
        InvertMatrix3(&inverse, PmatLoWorld(toIndex));
        MATRIX3Q result;
        result.row[0] = TransformVector(converted.row[0], inverse.row[0], inverse.row[1], inverse.row[2]);
        result.row[1] = TransformVector(converted.row[1], inverse.row[0], inverse.row[1], inverse.row[2]);
        result.row[2] = TransformVector(converted.row[2], inverse.row[0], inverse.row[1], inverse.row[2]);
        converted = result;
    }
    *(MATRIX3Q *)out = converted;
    return out;
}
