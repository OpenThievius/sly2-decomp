// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"

extern "C" {
MATRIX4 InvertMatrix4Affine(const MATRIX4 *);
MATRIX4 __ml__FRC7MATRIX4T0(const MATRIX4 &, const MATRIX4 &);

/* the matrix pmat taken from the space of pxfFrom to that of pxfTo; a null XF is the world */
MATRIX4 ConvertXfMatrix4(XF *pxfFrom, XF *pxfTo, MATRIX4 *pmat) return matResult;
{
    if (pxfFrom) {
        if (pxfTo)
            matResult = __ml__FRC7MATRIX4T0(__ml__FRC7MATRIX4T0(InvertMatrix4Affine(&pxfTo->matWorld), pxfFrom->matWorld), *pmat);
        else
            matResult = __ml__FRC7MATRIX4T0(pxfFrom->matWorld, *pmat);
    } else if (pxfTo) {
        matResult = __ml__FRC7MATRIX4T0(InvertMatrix4Affine(&pxfTo->matWorld), *pmat);
    } else {
        matResult = *pmat;
    }
}
}
