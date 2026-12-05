// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "matrix3q.h"
#include "vu0inline.h"

extern "C" {
MATRIX3Q *PmatLoWorld(s32 index);
}

/* a source three-row matrix, rotated by the from-matrix rows and then by the inverse of the to-matrix */
extern "C" void *ConvertLoMat(void *out, s32 fromIndex, s32 toIndex, void *source)
{
    MATRIX3Q *sourceMatrix = (MATRIX3Q *)source;
    MATRIX3Q converted;
    MATRIX3Q inverse;

    if (fromIndex != 0) {
        const MATRIX3Q *fromMatrix = PmatLoWorld(fromIndex);
        QW fromRow0 = fromMatrix->row[0];
        QW fromRow1 = fromMatrix->row[1];
        QW fromRow2 = fromMatrix->row[2];
        QW sourceRow0 = sourceMatrix->row[0];
        QW sourceRow1 = sourceMatrix->row[1];
        QW sourceRow2 = sourceMatrix->row[2];
        converted.row[2] = TransformVector(sourceRow2, fromRow0, fromRow1, fromRow2);
        converted.row[0] = TransformVector(sourceRow0, fromRow0, fromRow1, fromRow2);
        converted.row[1] = TransformVector(sourceRow1, fromRow0, fromRow1, fromRow2);
    } else {
        converted = *sourceMatrix;
    }

    if (toIndex != 0) {
        InvertMatrix3(&inverse, PmatLoWorld(toIndex));
        QW inverseRow0 = inverse.row[0];
        QW inverseRow1 = inverse.row[1];
        QW inverseRow2 = inverse.row[2];
        converted.row[0] = TransformVector(converted.row[0], inverseRow0, inverseRow1, inverseRow2);
        converted.row[1] = TransformVector(converted.row[1], inverseRow0, inverseRow1, inverseRow2);
        converted.row[2] = TransformVector(converted.row[2], inverseRow0, inverseRow1, inverseRow2);
    }

    *(MATRIX3Q *)out = converted;
    return out;
}
