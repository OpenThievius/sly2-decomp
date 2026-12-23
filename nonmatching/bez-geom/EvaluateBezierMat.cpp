// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu.h"
#include "vu0inline.h"

extern "C" {
void LoadRotateMatrix(MATRIX3Q *, QW);
void MatMulMatTransMat(MATRIX3Q *, MATRIX3Q *, MATRIX3Q *);
QW DecomposeRotateMatrix(MATRIX3Q *);
}

static inline void MulMatrix3(MATRIX3Q *pout, const MATRIX3Q &left, const MATRIX3Q &right)
{
    MATRIX3Q product;
    product.row[0] = TransformVectorRowsFirst(left.row[0], right.row[0], right.row[1], right.row[2]);
    pout->row[0] = product.row[0];
    product.row[1] = TransformVectorRowsFirst(left.row[1], right.row[0], right.row[1], right.row[2]);
    pout->row[1] = product.row[1];
    product.row[2] = TransformVectorRowsFirst(left.row[2], right.row[0], right.row[1], right.row[2]);
    pout->row[2] = product.row[2];
}

extern "C" void EvaluateBezierMat(float dt, float t, float gScale, MATRIX3Q *pmatStart, QW wStart, MATRIX3Q *pmatEnd, QW wEnd,
                                  MATRIX3Q *pmatOut, VU_VECTOR *pwOut)
{
    float u = t / dt;
    float uInv = 1.0f - u;
    if (pmatOut) {
        MATRIX3Q matStartAhead;
        MATRIX3Q matEndBehind;
        MATRIX3Q matBetween;
        MATRIX3Q matRotate;
        float gEnd = u * u * uInv;
        float uCubed = u * u * u;

        LoadRotateMatrix(&matRotate, VectorScaleX(wStart, VectorHolderFromFloat(u * uInv * uInv * dt).m_q));
        MulMatrix3(&matBetween, *pmatStart, matRotate);
        matStartAhead = matBetween;
        LoadRotateMatrix(&matRotate, VectorScaleX(wEnd, VectorHolderFromFloat(-gEnd * dt).m_q));
        MulMatrix3(&matBetween, *pmatEnd, matRotate);
        matEndBehind = matBetween;
        MatMulMatTransMat(&matBetween, &matStartAhead, &matEndBehind);
        QW between = DecomposeRotateMatrix(&matBetween);
        LoadRotateMatrix(&matRotate, VectorScaleX(between, VectorHolderFromFloat(gEnd * (3.0f - dt) + uCubed).m_q));
        MulMatrix3(&matBetween, matStartAhead, matRotate);
        *pmatOut = matBetween;
    }
    if (pwOut) {
        QW gBetween = VectorHolderMoveFloat((u * (6.0f - u * 6.0f)) / dt).m_q;
        QW blend;
        {
            MATRIX3Q matBetween;
            MatMulMatTransMat(&matBetween, pmatStart, pmatEnd);
            blend = BlendThreeX(gBetween, DecomposeRotateMatrix(&matBetween),
                                VectorHolderFromFloat(1.0f - u * (4.0f - u * 3.0f)).m_q, wStart,
                                VectorHolderFromFloat(u * (u * 3.0f + -2.0f)).m_q, wEnd);
        }
        pwOut->m_q = VectorScaleX(blend, VectorHolderFromFloat(gScale).m_q);
    }
}
