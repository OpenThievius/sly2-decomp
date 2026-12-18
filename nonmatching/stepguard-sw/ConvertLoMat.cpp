// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "matrix3q.h"
#include "vu0inline.h"

extern "C" {
MATRIX3Q *PmatLoWorld(s32 index);
}

extern "C" void *ConvertLoMat(void *out, s32 fromIndex, s32 toIndex, void *source)
{
    MATRIX3Q *sourceMatrix = (MATRIX3Q *)source;
    MATRIX3Q converted;
    MATRIX3Q kept;

    if (fromIndex != 0) {
        MATRIX3Q rotated;
        const MATRIX3Q *fromMatrix = PmatLoWorld(fromIndex);
        QW fromRow0 = fromMatrix->row[0];
        QW fromRow1 = fromMatrix->row[1];
        QW fromRow2 = fromMatrix->row[2];
        QW sourceRow0 = sourceMatrix->row[0];
        QW sourceRow1 = sourceMatrix->row[1];
        QW sourceRow2 = sourceMatrix->row[2];
        rotated.row[2] = TransformVectorRowsFirst(sourceRow2, fromRow0, fromRow1, fromRow2);
        rotated.row[0] = TransformVectorRowsFirst(sourceRow0, fromRow0, fromRow1, fromRow2);
        rotated.row[1] = TransformVectorRowsFirst(sourceRow1, fromRow0, fromRow1, fromRow2);
        kept = rotated;
        converted = rotated;
    } else {
        converted = *sourceMatrix;
    }

    if (toIndex != 0) {
        MATRIX3Q inverse;
        MATRIX3Q rotated;
        InvertMatrix3(&inverse, PmatLoWorld(toIndex));
        QW inverseRow0 = inverse.row[0];
        QW inverseRow1 = inverse.row[1];
        QW inverseRow2 = inverse.row[2];
        rotated.row[0] = TransformVectorRowsFirst(converted.row[0], inverseRow0, inverseRow1, inverseRow2);
        rotated.row[1] = TransformVectorRowsFirst(converted.row[1], inverseRow0, inverseRow1, inverseRow2);
        rotated.row[2] = TransformVectorRowsFirst(converted.row[2], inverseRow0, inverseRow1, inverseRow2);
        kept = rotated;
        converted = rotated;
    }

    *(MATRIX3Q *)out = converted;
    return out;
}
