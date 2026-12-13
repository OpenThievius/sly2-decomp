// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "sly2.h"

extern "C" {
void BuildXfSpinRateMatrix(MATRIX4 *pmat, int arg1, int arg2, QW w);
QW ConvertDeulToW__FP6VECTORN20(QW deul, QW rate);

/* the spin-rate matrix of an Euler-angle rate: converts the rate to an angular velocity first */
MATRIX4 BuildXfAngularRateMatrix(int arg1, int arg2, QW euler, QW rate) return matResult;
{
    MATRIX4 mat;
    MATRIX4 *pmat = &mat;
    BuildXfSpinRateMatrix(pmat, arg1, arg2, ConvertDeulToW__FP6VECTORN20(euler, rate));
    matResult = *pmat;
}
}
