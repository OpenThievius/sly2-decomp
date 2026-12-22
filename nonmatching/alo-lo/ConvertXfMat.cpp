// SPDX-License-Identifier: GPL-3.0-or-later
// ConvertXfMat: a rotation in one transform's space expressed in another's, by value (hidden pointer first). A null transform is the world.
#include "sly2.h"
#include "xf.h"
#include "matrix3q.h"
#include "vu0inline.h"

/* first times second: each row of first through the three rows of second */
static inline MATRIX3Q MultiplyRotations(const MATRIX3Q &first, const MATRIX3Q &second) return product
{
    MATRIX3Q result;
    QW row0 = second.row[0];
    QW row1 = second.row[1];
    QW row2 = second.row[2];
    result.row[0] = TransformVectorRowsFirst(first.row[0], row0, row1, row2);
    product.row[0] = result.row[0];
    result.row[1] = TransformVectorRowsFirst(first.row[1], row0, row1, row2);
    product.row[1] = result.row[1];
    result.row[2] = TransformVectorRowsFirst(first.row[2], row0, row1, row2);
    product.row[2] = result.row[2];
}

static inline MATRIX3Q InverseRotation(const MATRIX3Q &rotation) return inverse
{
    InvertMatrix3(&inverse, &rotation);
}

extern "C" MATRIX3 *ConvertXfMat(MATRIX3 *pmatConverted, XF *pxfFrom, XF *pxfTo, const MATRIX3Q *pmat)
{
    if (pxfFrom) {
        if (pxfTo) {
            MATRIX3Q product = MultiplyRotations(*pmat, MultiplyRotations(*(const MATRIX3Q *)&pxfFrom->matWorld, InverseRotation(*(const MATRIX3Q *)&pxfTo->matWorld)));
            memcpy(pmatConverted, &product, sizeof(MATRIX3));
        } else {
            MATRIX3Q product = MultiplyRotations(*pmat, *(const MATRIX3Q *)&pxfFrom->matWorld);
            memcpy(pmatConverted, &product, sizeof(MATRIX3));
        }
    } else if (pxfTo) {
        MATRIX3Q product = MultiplyRotations(*pmat, InverseRotation(*(const MATRIX3Q *)&pxfTo->matWorld));
        memcpy(pmatConverted, &product, sizeof(MATRIX3));
    } else {
        memcpy(pmatConverted, pmat, sizeof(MATRIX3));
    }
    return pmatConverted;
}
