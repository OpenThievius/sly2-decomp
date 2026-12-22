// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"
#include "ps2inline.h"
#include "vu0inline.h"

/* the rate of change of an XF's local matrix for a linear rate `vecRate`: a moving kind's position row, or the off-diagonal or scale
   elements of the kinds whose three values are not a position (XF::dof) */
extern "C" MATRIX4 BuildXfLinearRateMatrix(XF *pxf, QW vecRate) return mat
{
    memset(&mat, 0, sizeof(MATRIX4));
    switch ((u32)pxf->dof) {
    case 1:
    case 4:
    case 5:
    case 9:
    case 10: {
        float z = LaneZInGeneralRegister(vecRate);
        float y = LaneYInGeneralRegister(vecRate);
        StoreLaneXWord(&mat.mat[3][0], vecRate);
        mat.mat[3][1] = y;
        mat.mat[3][2] = z;
        break;
    }
    case 11: {
        float z = LaneZInGeneralRegister(vecRate);
        float y = LaneYInGeneralRegister(vecRate);
        StoreLaneXWord(&mat.mat[1][0], vecRate);
        mat.mat[2][0] = y;
        mat.mat[2][1] = z;
        break;
    }
    case 12: {
        float z = LaneZInGeneralRegister(vecRate);
        float y = LaneYInGeneralRegister(vecRate);
        StoreLaneXWord(&mat.mat[0][0], vecRate);
        mat.mat[1][1] = y;
        mat.mat[2][2] = z;
        break;
    }
    case 0:
    case 15:
        break;
    }
}
