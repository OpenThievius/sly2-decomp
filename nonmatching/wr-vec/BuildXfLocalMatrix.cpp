// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"
#include "ps2inline.h"
#include "matrix3q.h"
extern "C" MATRIX3 *LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(MATRIX3 *, QW);
extern "C" VECTOR *__as__6VECTORG9VU_VECTOR(VECTOR *, QW);

extern "C" MATRIX4 *BuildXfLocalMatrix(MATRIX4 *out, XF *xf, QW value)
{
    switch (xf->dof) {
    case 0:
    case 8:
    case 13:
    case 14:
    case 15:
        break;
    case 1:
    case 4:
    case 5:
    case 9:
    case 10:
        memcpy(out, &xf->mat, sizeof(*out));
        out->mat[3][0] = LaneX(value);
        out->mat[3][2] = LaneZInGeneralRegister(value);
        out->mat[3][1] = LaneYInGeneralRegister(value);
        break;
    case 2:
    case 3:
        memcpy(out, &xf->mat, sizeof(*out));
        break;
    case 6:
    case 7: {
        MATRIX3Q rotation;
        LoadRotateMatrixEuler__FP6VECTORP7MATRIX3((MATRIX3 *)&rotation, value);
        __as__6VECTORG9VU_VECTOR((VECTOR *)&out->row[3], xf->mat.row[3]);
        out->row[0] = rotation.row[0];
        out->row[1] = rotation.row[1];
        out->row[2] = rotation.row[2];
        out->mat[3][3] = 1.0f;
        out->mat[2][3] = 0.0f;
        out->mat[1][3] = 0.0f;
        out->mat[0][3] = 0.0f;
        break;
    }
    case 11:
        memcpy(out, &xf->mat, sizeof(*out));
        out->mat[1][0] = LaneX(value);
        out->mat[2][1] = LaneZInGeneralRegister(value);
        out->mat[2][0] = LaneYInGeneralRegister(value);
        break;
    case 12:
        memcpy(out, &xf->mat, sizeof(*out));
        out->mat[0][0] = LaneX(value);
        out->mat[2][2] = LaneZInGeneralRegister(value);
        out->mat[1][1] = LaneYInGeneralRegister(value);
        break;
    }
    return out;
}
