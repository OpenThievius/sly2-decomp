// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "matrix3q.h"
#include "xf.h"
#include "sly2.h"

void *memcpy(void *, const void *, unsigned int);
extern "C" {
MATRIX3Q LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(QW eul);
QW *__as__6VECTORG9VU_VECTOR(QW *self, QW value);
/* The transform's matrix with value put in as its degree of freedom (XF::dof) says. */
#ifdef __mips__
MATRIX4 BuildXfLocalMatrix(XF *pxf, QW value) return mat;
{
#else
MATRIX4 BuildXfLocalMatrix(XF *pxf, QW value)
{
    MATRIX4 mat;
#endif
    MATRIX4 *dest = &mat;
    switch (pxf->dof) {
    case 1: case 4: case 5: case 9: case 10: {
        memcpy(dest, &pxf->mat, sizeof(MATRIX4));
        float z = LaneZInGeneralRegister(value);
        float y = LaneYInGeneralRegister(value);
        StoreLaneXWord(&dest->mat[3][0], value);
        dest->mat[3][1] = y;
        dest->mat[3][2] = z;
        break;
    }
    case 2: case 3:
        memcpy(dest, &pxf->mat, sizeof(MATRIX4));
        break;
    case 6: case 7: {
        MATRIX3Q rotation = LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(value);
        __as__6VECTORG9VU_VECTOR(&dest->row[3], pxf->mat.row[3]);
        *(MATRIX3Q *)dest = rotation;
        dest->mat[3][3] = 1.0f;
        *(int *)&dest->mat[2][3] = 0;
        *(int *)&dest->mat[1][3] = 0;
        *(int *)&dest->mat[0][3] = 0;
        break;
    }
    case 11: {
        memcpy(dest, &pxf->mat, sizeof(MATRIX4));
        float z = LaneZInGeneralRegister(value);
        float y = LaneYInGeneralRegister(value);
        StoreLaneXWord(&dest->mat[1][0], value);
        dest->mat[2][0] = y;
        dest->mat[2][1] = z;
        break;
    }
    case 12: {
        memcpy(dest, &pxf->mat, sizeof(MATRIX4));
        float z = LaneZInGeneralRegister(value);
        float y = LaneYInGeneralRegister(value);
        StoreLaneXWord(&dest->mat[0][0], value);
        dest->mat[1][1] = y;
        dest->mat[2][2] = z;
        break;
    }
    case 0: case 8: case 13: case 14: case 15:
        break;
    }
#ifndef __mips__
    return mat;
#endif
}
}
