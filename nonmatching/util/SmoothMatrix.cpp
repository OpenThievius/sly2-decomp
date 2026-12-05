// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "slotso.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "ps2inline.h"

extern "C" void MatMulMatTransMat(MATRIX3 *, const MATRIX3Q *, const MATRIX3Q *);
extern "C" void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3 *, float *, QW *);
extern "C" float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
extern "C" void LoadRotateMatrixRad(MATRIX3Q *, float, QW);

union DELTAMATRIX
{
    MATRIX3 mat;
    MATRIX3Q quad;
};

extern "C" void SmoothMatrix(float dt, MATRIX3Q *from, MATRIX3Q *to, SMP *psmp, MATRIX3Q *out, QW *pvelocity)
{
    float velocity[3];
    float rad;
    MATRIX3Q rotated;
    MATRIX3Q step;
    DELTAMATRIX delta;
    QW axis;
    MatMulMatTransMat(&delta.mat, from, to);
    DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(&delta.mat, &rad, &axis);
    float smoothed = GSmooth__FfffP3SMPPf(0.0f, rad, dt, psmp, velocity);
    if (out != 0)
    {
        if (smoothed == rad)
        {
            *out = *to;
        }
        else
        {
            LoadRotateMatrixRad(&step, smoothed, axis);
            rotated.row[2] = TransformVector(from->row[2], step.row[0], step.row[1], step.row[2]);
            rotated.row[0] = TransformVector(from->row[0], step.row[0], step.row[1], step.row[2]);
            rotated.row[1] = TransformVector(from->row[1], step.row[0], step.row[1], step.row[2]);
            delta.quad = *out = rotated;
        }
    }
    if (pvelocity != 0)
    {
        QW scale = VectorFromWord(*(u32 *)&velocity[0]);
        *pvelocity = VectorScaleX(axis, scale);
    }
}
