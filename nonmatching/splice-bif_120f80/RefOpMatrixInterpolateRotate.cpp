// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "matrix3q.h"
#include "vu0inline.h"
extern "C" void MatMulMatTransMat(MATRIX3Q *, MATRIX4 *, MATRIX4 *);
extern "C" void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3Q *, float *, VECTOR *);
extern "C" void LoadRotateMatrixRad(MATRIX3Q *, QW, float);
extern "C" CRef *CRef_CopyConstruct(CRef *, const CRef *);
extern "C" CRef *RefOpMatrixInterpolateRotate(CRef *result, int count, CRef *args, void *frame)
{
    MATRIX3Q relative;
    VECTOR axis;
    float angle;
    MatMulMatTransMat(&relative, args[0].m_tag.m_pmatrix, args[1].m_tag.m_pmatrix);
    DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(&relative, &angle, &axis);
    CRef value;
    value.SetTag(TAGK_Matrix);
    MATRIX4 *matrix = value.m_tag.m_pmatrix;
    memset(matrix, 0, sizeof(MATRIX4));
    matrix->mat[0][0] = 1.0f;
    matrix->mat[3][3] = 1.0f;
    matrix->mat[2][2] = 1.0f;
    matrix->mat[1][1] = 1.0f;
    MATRIX3Q rotation;
    LoadRotateMatrixRad(&rotation, *(QW *)&axis, angle * args[2].m_tag.m_g);
    MATRIX4 *base = args[0].m_tag.m_pmatrix;
    MATRIX3Q transformed;
    transformed.row[0] = TransformVectorRowsFirst(base->row[0], rotation.row[0], rotation.row[1], rotation.row[2]);
    transformed.row[1] = TransformVectorRowsFirst(base->row[1], rotation.row[0], rotation.row[1], rotation.row[2]);
    transformed.row[2] = TransformVectorRowsFirst(base->row[2], rotation.row[0], rotation.row[1], rotation.row[2]);
    *(MATRIX3Q *)matrix = transformed;
    CRef_CopyConstruct(result, &value);
    return result;
}
