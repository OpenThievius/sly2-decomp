// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "sly2.h"
#include "vec_api.h"
#include "xf.h"

extern "C" {
MATRIX4 BuildXfSpinRateMatrix(XF *pxf, const MATRIX4 &matRotation, QW w);

/* the spin-rate matrix of an Euler-angle rate: converts the rate to an angular velocity first */
MATRIX4 BuildXfAngularRateMatrix(XF *pxf, const MATRIX4 &matRotation, QW euler, QW rate) return matResult;
{
    matResult = BuildXfSpinRateMatrix(pxf, matRotation, ConvertDeulToW__FP6VECTORN20(euler, rate));
}
}
