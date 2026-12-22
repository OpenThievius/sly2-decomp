// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "matrix3q.h"
#include "xf.h"
#include "ps2inline.h"
#include "vu0inline.h"

/* rows of mat each rotated by the three rows of rotation */
static inline void RotateMatrix3(MATRIX3Q *out, const MATRIX4 &rotation, const MATRIX4 &mat)
{
    MATRIX3Q result;
    result.row[0] = TransformVectorRowsFirst(mat.row[0], rotation.row[0], rotation.row[1], rotation.row[2]);
    out->row[0] = result.row[0];
    result.row[1] = TransformVectorRowsFirst(mat.row[1], rotation.row[0], rotation.row[1], rotation.row[2]);
    out->row[1] = result.row[1];
    result.row[2] = TransformVectorRowsFirst(mat.row[2], rotation.row[0], rotation.row[1], rotation.row[2]);
    out->row[2] = result.row[2];
}

/* the rate of change of a rotation `matRotation` that spins at the angular velocity `w`: the cross-product matrix of w applied to its rows */
extern "C" MATRIX4 BuildXfSpinRateMatrix(XF *pxf, const MATRIX4 &matRotation, QW w) return mat
{
    MATRIX3Q rotated;
    memset(&mat, 0, sizeof(MATRIX4));
    float x = LaneX(w);
    float y = LaneYInGeneralRegister(w);
    float z = LaneZInGeneralRegister(w);
    mat.mat[0][1] = z;
    mat.mat[0][2] = -y;
    mat.mat[1][0] = -z;
    mat.mat[1][2] = x;
    mat.mat[2][0] = y;
    mat.mat[2][1] = -x;
    RotateMatrix3(&rotated, mat, matRotation);
    mat.row[0] = rotated.row[0];
    mat.row[1] = rotated.row[1];
    mat.row[2] = rotated.row[2];
    mat.mat[2][3] = 0.0f;
    mat.mat[1][3] = 0.0f;
    mat.mat[0][3] = 0.0f;
}
