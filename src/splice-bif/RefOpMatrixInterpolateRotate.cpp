// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "vu0inline.h"
#include "matrix3q.h"
struct CFrame;
void *memset(void *, int, unsigned int);
extern "C" {
void MatMulMatTransMat(MATRIX3Q *product, MATRIX3Q *left, MATRIX3Q *right);
void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3Q *matrix, float *angle, VECTOR *axis);
MATRIX3Q LoadRotateMatrixRad(QW axis, float angle);
}

/* makes `value` a new identity matrix. An inline, not open code: open code keeps &result in one saved register from the
   SetTag call to the end, retail computes it again after LoadRotateMatrixRad (open code scores 17) */
static inline void SetIdentityMatrix(CRef *value)
{
    value->SetTag(TAGK_Matrix);
    float *elements = (float *)value->m_tag.m_pmatrix;
    memset(elements, 0, sizeof(MATRIX4));
    elements[15] = 1.0f;
    elements[10] = 1.0f;
    elements[5] = 1.0f;
    elements[0] = 1.0f;
}

/* Script built-in: the rotation from arguments[0] to arguments[1], scaled by arguments[2] (its angle), applied to arguments[0]: a new matrix.
   Retail stores each product row twice (0x50 and 0xB0) before loading the next: the second, write-only copy is productCopy (as in InitJtLookRig) */
extern "C" CRef RefOpMatrixInterpolateRotate(int count, CRef *arguments, CFrame *frame)
{
    MATRIX3Q between;
    VECTOR axis;
    float angle;
    MatMulMatTransMat(&between, (MATRIX3Q *)arguments[0].m_tag.m_pmatrix, (MATRIX3Q *)arguments[1].m_tag.m_pmatrix);
    DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(&between, &angle, &axis);
    CRef result;
    SetIdentityMatrix(&result);
    MATRIX3Q *resultRows = (MATRIX3Q *)result.m_tag.m_pmatrix;
    MATRIX3Q product;
    MATRIX3Q rotation = LoadRotateMatrixRad(*(QW *)&axis, angle * arguments[2].m_tag.m_g);
    MATRIX3Q productCopy;
    QW *source = ((MATRIX3Q *)arguments[0].m_tag.m_pmatrix)->row;
    product.row[0] = TransformVectorRowsFirst(source[0], rotation.row[0], rotation.row[1], rotation.row[2]);
    productCopy.row[0] = product.row[0];
    product.row[1] = TransformVectorRowsFirst(source[1], rotation.row[0], rotation.row[1], rotation.row[2]);
    productCopy.row[1] = product.row[1];
    product.row[2] = TransformVectorRowsFirst(source[2], rotation.row[0], rotation.row[1], rotation.row[2]);
    productCopy.row[2] = product.row[2];
    *resultRows = product;
    return result;
}
