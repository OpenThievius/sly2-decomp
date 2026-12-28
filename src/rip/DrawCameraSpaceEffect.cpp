// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "rip.h"
#include "cm.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "vectorquad.h"
#include "ripkinds.h"

int DrawEffectAt(RIP *effect, QW pos, MATRIX3Q *rotation);
extern "C" {
QW ConvertCmScreenToWorld(CM *, QW);
MATRIX3Q MatMulMatTransMat(MATRIX3Q *, MATRIX3Q *);
void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3 *pmat, float *prad, VECTOR *pnormal);
MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);
extern CM g_cm;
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
extern "C" void DrawCameraSpaceEffect(SMACK *effect)
{
    MATRIX3Q toCamera;
    MATRIX3Q turn;
    MATRIX3Q spin;
    MATRIX3Q drawn;
    VECTORQUAD axis;
    float angle;
    QW pos = ConvertCmScreenToWorld(&g_cm, effect->posCamera);
    toCamera = MatMulMatTransMat(&effect->rotation, (MATRIX3Q *)&g_cm.mat);
    DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR((MATRIX3 *)&toCamera, &angle, &axis.v);
    float lifeFraction = (g_2dded0.t - effect->tStart) / effect->dtLifetime;
    turn = LoadRotateMatrixRad(axis.q, angle * lifeFraction);
    spin = LoadRotateMatrixRad(effect->flight->spinAxis, 2.0f * lifeFraction * 3.1415927f);
    drawn = MulBasis(effect->rotation, MulBasis(spin, turn));
    DrawEffectAt(effect, pos, &drawn);
}
