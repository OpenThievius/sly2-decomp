// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "rip.h"
#include "cm.h"
#include "matrix3q.h"
#include "vu0inline.h"

union VU_VECTOR { QW q; VECTOR v; };
/* the flight an effect in camera space is given; only the word read here */
struct SMACKFLIGHT { u8 unknown_0x0[0x40]; QW spinAxis; };

/* an effect in camera space */
struct SMACK : RIP {
    /* 0xF0 */ SMACKFLIGHT *flight;
    u8 unknown_0xF4[0xC];
    /* 0x100 */ QW posCamera;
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

/* Draws the effect at its place in camera space, turning from its first rotation to the camera's and spinning once about its flight's axis
   over its life. */
extern "C" void RenderSmack(SMACK *effect)
{
    MATRIX3Q toCamera;
    MATRIX3Q turn;
    MATRIX3Q spin;
    MATRIX3Q drawn;
    VU_VECTOR axis;
    float angle;
    QW pos = ConvertCmScreenToWorld(&B_002DDF40, effect->posCamera);
    MATRIX3Q *rotation = (MATRIX3Q *)&effect->field_0x40;
    toCamera = MatMulMatTransMat(rotation, (MATRIX3Q *)&B_002DDF40.mat);
    DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(&toCamera, &angle, &axis.v);
    float lifeFraction = (g_2dded0.t - effect->tStart) / effect->dtLifetime;
    turn = LoadRotateMatrixRad(axis.q, angle * lifeFraction);
    spin = LoadRotateMatrixRad(effect->flight->spinAxis, 2.0f * lifeFraction * 3.1415927f);
    drawn = MulBasis(*rotation, MulBasis(spin, turn));
    FRenderRipPosMat__FP3RIPP2CMP6VECTORP7MATRIX3(effect, pos, &drawn);
}
