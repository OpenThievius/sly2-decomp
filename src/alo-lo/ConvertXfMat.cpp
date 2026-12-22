// SPDX-License-Identifier: GPL-3.0-or-later
// ConvertXfMat: a rotation in one transform's space expressed in another's, by value (hidden pointer first). A null transform is the world.
#include "sly2.h"
#include "xf.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "vu0class.h"

/* retail returns the inverse by value (GetSoAngularVelocityVec declares it the same way) */
extern "C" MATRIX3Q InverseOf(const MATRIX3Q &mat) asm("InvertMatrix3");

extern "C" MATRIX3 *ConvertXfMat(MATRIX3 *pmatConverted, XF *pxfFrom, XF *pxfTo, const MATRIX3Q *pmat)
{
    if (pxfFrom) {
        if (pxfTo) {
            MATRIX3Q product = TransformRows3(*pmat, TransformRows3(*(const MATRIX3Q *)&pxfFrom->matWorld, InverseOf(*(const MATRIX3Q *)&pxfTo->matWorld)));
            memcpy(pmatConverted, &product, sizeof(MATRIX3));
        } else {
            MATRIX3Q product = TransformRows3(*pmat, *(const MATRIX3Q *)&pxfFrom->matWorld);
            memcpy(pmatConverted, &product, sizeof(MATRIX3));
        }
    } else if (pxfTo) {
        MATRIX3Q product = TransformRows3(*pmat, InverseOf(*(const MATRIX3Q *)&pxfTo->matWorld));
        memcpy(pmatConverted, &product, sizeof(MATRIX3));
    } else {
        memcpy(pmatConverted, pmat, sizeof(MATRIX3));
    }
    return pmatConverted;
}
