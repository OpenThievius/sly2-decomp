// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "vu0inline.h"
#include "matrix3q.h"
struct CFrame;
void *memset(void *, int, unsigned int);
extern "C" {
void MatMulMatTransMat(MATRIX3Q *pmatOut, MATRIX3Q *pmatLeft, MATRIX3Q *pmatRight);
void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3Q *pmat, float *prad, VECTOR *pnormal);
MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);
}

/* makes pref a new identity matrix. An inline, not open code: open code keeps &refMatrix in one saved register from the
   SetTag call to the end, retail computes it again after LoadRotateMatrixRad (open code scores 17) */
static inline void SetIdentityMatrix(CRef *pref)
{
    pref->SetTag(TAGK_Matrix);
    float *pg = (float *)pref->m_tag.m_pmatrix;
    memset(pg, 0, 0x40);
    pg[15] = 1.0f;
    pg[10] = 1.0f;
    pg[5] = 1.0f;
    pg[0] = 1.0f;
}

/* the rotation from aref[0] to aref[1], scaled by aref[2] (its angle), applied to aref[0]: a new matrix. Retail stores each
   product row twice (0x50 and 0xB0) before loading the next: the second, write-only copy is matProduct (as in InitJtLookRig) */
extern "C" CRef RefOpMatrixInterpolateRotate(int carg, CRef *aref, CFrame *pframe)
{
    MATRIX3Q matBetween;
    VECTOR normal;
    float rad;
    MatMulMatTransMat(&matBetween, (MATRIX3Q *)aref[0].m_tag.m_pmatrix, (MATRIX3Q *)aref[1].m_tag.m_pmatrix);
    DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(&matBetween, &rad, &normal);
    CRef refMatrix;
    SetIdentityMatrix(&refMatrix);
    MATRIX3Q *pmat = (MATRIX3Q *)refMatrix.m_tag.m_pmatrix;
    MATRIX3Q mat;
    MATRIX3Q matRotate = LoadRotateMatrixRad(*(QW *)&normal, rad * aref[2].m_tag.m_g);
    MATRIX3Q matProduct;
    QW *pmatSource = ((MATRIX3Q *)aref[0].m_tag.m_pmatrix)->row;
    mat.row[0] = TransformVectorRowsFirst(pmatSource[0], matRotate.row[0], matRotate.row[1], matRotate.row[2]);
    matProduct.row[0] = mat.row[0];
    mat.row[1] = TransformVectorRowsFirst(pmatSource[1], matRotate.row[0], matRotate.row[1], matRotate.row[2]);
    matProduct.row[1] = mat.row[1];
    mat.row[2] = TransformVectorRowsFirst(pmatSource[2], matRotate.row[0], matRotate.row[1], matRotate.row[2]);
    matProduct.row[2] = mat.row[2];
    *pmat = mat;
    return refMatrix;
}
