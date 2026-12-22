// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "rip.h"
#include "cm.h"
#include "matrix3q.h"
#include "vu0inline.h"

union VU_VECTOR { QW q; VECTOR v; };
struct SMACKI { u8 unknown_0x0[0x40]; QW axis; };
struct SMACK : RIP {
    SMACKI *psmacki; /* 0xF0 */
    u8 unknown_0xF4[0xC];
    QW posScreen; /* 0x100 */
};
extern "C" {
QW ConvertCmScreenToWorld(CM *, QW);
MATRIX3Q MatMulMatTransMat(MATRIX3Q *, MATRIX3Q *);
void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3Q *, float *, VECTOR *);
MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);
int FRenderRipPosMat__FP3RIPP2CMP6VECTORP7MATRIX3(RIP *, QW, MATRIX3Q *);
extern CM B_002DDF40;
}

/* the rows of matrix each rotated by the three rows of basis */
static inline MATRIX3Q MulBasis(const MATRIX3Q &matrix, const MATRIX3Q &basis) return product
{
    MATRIX3Q result;
    result.row[0] = TransformVector(matrix.row[0], basis.row[0], basis.row[1], basis.row[2]);
    product.row[0] = result.row[0];
    result.row[1] = TransformVector(matrix.row[1], basis.row[0], basis.row[1], basis.row[2]);
    product.row[1] = result.row[1];
    result.row[2] = TransformVector(matrix.row[2], basis.row[0], basis.row[1], basis.row[2]);
    product.row[2] = result.row[2];
}

extern "C" void RenderSmack(SMACK *psmack)
{
    MATRIX3Q copy;
    MATRIX3Q turn;
    MATRIX3Q spin;
    MATRIX3Q result;
    VU_VECTOR axis;
    float rad;
    QW pos = ConvertCmScreenToWorld(&B_002DDF40, psmack->posScreen);
    MATRIX3Q *pmat = (MATRIX3Q *)&psmack->field_0x40;
    copy = MatMulMatTransMat(pmat, (MATRIX3Q *)&B_002DDF40.mat);
    DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(&copy, &rad, &axis.v);
    float fraction = (g_2dded0.t - psmack->tStart) / psmack->dtLifetime;
    turn = LoadRotateMatrixRad(axis.q, rad * fraction);
    spin = LoadRotateMatrixRad(psmack->psmacki->axis, 2.0f * fraction * 3.1415927f);
    result = MulBasis(*pmat, MulBasis(spin, turn));
    FRenderRipPosMat__FP3RIPP2CMP6VECTORP7MATRIX3(psmack, pos, &result);
}
