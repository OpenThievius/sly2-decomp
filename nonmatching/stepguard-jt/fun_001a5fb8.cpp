// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cm.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern "C" {
void func_001A5EE8(void *, MATRIX4 *, float, float);
void *__as__6VECTORG9VU_VECTOR(void *, QW);
}

extern "C" void func_001A5FB8(void *plo, QW posA, QW posB, float width, float g)
{
    MATRIX3Q basis;
    QW diff = VectorSub(posB, posA);
    QW toPoint = VectorSub(posA, B_002DDF40.mat.row[3]);
    basis.row[1] = CrossProduct(toPoint, diff);
    float norm = LaneX(SqrtX(SquaredLength(basis.row[1])));
    if (0.01f < norm) {
        MATRIX4 mat;
        MATRIX4 *pmat = &mat;
        float scale = width / norm;
        QW sideRaw = CrossProduct(basis.row[1], diff);
        basis.row[0] = ScaleByReciprocalX(sideRaw, SqrtX(SquaredLength(sideRaw)));
        basis.row[1] = VectorScaleX(basis.row[1], VectorHolderFromFloat(scale).m_q);
        basis.row[2] = VectorScaleX(diff, VectorHolderFromFloat(0.01f).m_q);
        __as__6VECTORG9VU_VECTOR(&pmat->row[3], posA);
        pmat->row[0] = basis.row[0];
        pmat->row[1] = basis.row[1];
        pmat->row[2] = basis.row[2];
        mat.mat[2][3] = 0.0f;
        mat.mat[1][3] = 0.0f;
        mat.mat[0][3] = 0.0f;
        pmat->mat[3][3] = 1.0f;
        func_001A5EE8(plo, &mat, g, g);
    }
}
