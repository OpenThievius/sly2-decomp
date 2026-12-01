// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "matrix3q.h"
#include "vu0inline.h"

extern "C" {
extern const QW g_2a2dc0;
extern const QW g_2a2db0;
MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);
}

/* the pan about g_2a2dc0, then the tilt about g_2a2db0 (negated): each row of the tilt matrix goes through the pan matrix.
   MATRIX3 is 4-byte aligned, so returning it by value copies with memcpy as retail does */
extern "C" MATRIX3 *LoadRotateMatrixPanTilt(MATRIX3 *out, float pan, float tilt)
{
    MATRIX3Q product;
    MATRIX3Q panMatrix = LoadRotateMatrixRad(g_2a2dc0, pan);
    MATRIX3Q tiltMatrix = LoadRotateMatrixRad(g_2a2db0, -tilt);
    QW first = TransformVector(tiltMatrix.row[0], panMatrix.row[0], panMatrix.row[1], panMatrix.row[2]);
    QW second = TransformVector(tiltMatrix.row[1], panMatrix.row[0], panMatrix.row[1], panMatrix.row[2]);
    QW third = TransformVector(tiltMatrix.row[2], panMatrix.row[0], panMatrix.row[1], panMatrix.row[2]);
    product.row[0] = first;
    product.row[1] = second;
    product.row[2] = third;
    MATRIX3Q copy = product;
    memcpy(out, &product, sizeof(MATRIX3));
    return out;
}
