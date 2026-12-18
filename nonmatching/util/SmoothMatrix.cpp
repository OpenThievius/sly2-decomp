// SPDX-License-Identifier: GPL-3.0-or-later
// SmoothMatrix 0x11C950: turn `from` toward `to` through GSmooth on the angle between them, writing the stepped
// rotation to `out` and, when asked, the angular velocity (axis times smoothed rate) to `pvelocity`.
#include "sly2.h"
#include "slotso.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "ps2inline.h"

extern "C" void MatMulMatTransMat(MATRIX3 *, const MATRIX3Q *, const MATRIX3Q *);
extern "C" void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3 *, float *, QW *);
extern "C" float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
extern "C" MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);

union DELTAMATRIX
{
    MATRIX3 mat;
    MATRIX3Q quad;
};

extern "C" void SmoothMatrix(float dt, MATRIX3Q *from, MATRIX3Q *to, SMP *psmp, MATRIX3Q *out, QW *pvelocity)
{
    struct { QW axis; DELTAMATRIX delta; } f;
    float rad;
    float velocity;
    MatMulMatTransMat(&f.delta.mat, from, to);
    DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(&f.delta.mat, &rad, &f.axis);
    float smoothed = GSmooth__FfffP3SMPPf(0.0f, rad, dt, psmp, &velocity);
    if (out != 0)
    {
        if (smoothed == rad)
        {
            *out = *to;
        }
        else
        {
            MATRIX3Q step = LoadRotateMatrixRad(f.axis, smoothed);
            MATRIX3Q rotated;
            QW step0 = step.row[0];
            QW step1 = step.row[1];
            QW step2 = step.row[2];
            rotated.row[1] = TransformVector(from->row[1], step0, step1, step2);
            rotated.row[2] = TransformVector(from->row[2], step0, step1, step2);
            rotated.row[0] = TransformVector(from->row[0], step0, step1, step2);
            f.delta.quad = *out = rotated;
        }
    }
    if (pvelocity != 0)
    {
        VectorHolder scale = VectorHolderFromWord(*(u32 *)&velocity);
        *pvelocity = VectorScaleX(f.axis, scale.m_q);
    }
}
