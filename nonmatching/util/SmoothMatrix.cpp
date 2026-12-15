/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "slotso.h"
#include "matrix3q.h"
#include "vu0inline.h"
extern "C" {
void MatMulMatTransMat(MATRIX3 *, const MATRIX3Q *, const MATRIX3Q *);
void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3 *, float *, VECTOR *);
float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
void LoadRotateMatrixRad(MATRIX3Q *, QW, float);
void SmoothMatrix(float dt, MATRIX3Q *from, MATRIX3Q *to, SMP *smp, MATRIX3Q *out, QW *velocity)
{
    VECTOR axis;
    MATRIX3 delta;
    float rad;
    float rate;
    MatMulMatTransMat(&delta, from, to);
    DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(&delta, &rad, &axis);
    float step = GSmooth__FfffP3SMPPf(0.0f, rad, dt, smp, &rate);
    if (out != 0) {
        if (step == rad) {
            *out = *to;
        } else {
            MATRIX3Q rotation;
            LoadRotateMatrixRad(&rotation, *(QW *)&axis, step);
            MATRIX3Q rotated;
            rotated.row[0] = TransformVectorRowsFirst(from->row[0], rotation.row[0], rotation.row[1], rotation.row[2]);
            rotated.row[1] = TransformVectorRowsFirst(from->row[1], rotation.row[0], rotation.row[1], rotation.row[2]);
            rotated.row[2] = TransformVectorRowsFirst(from->row[2], rotation.row[0], rotation.row[1], rotation.row[2]);
            *out = rotated;
        }
    }
    if (velocity != 0) {
        VectorHolder scale = VectorHolderFromWord(*(u32 *)&rate);
        *velocity = VectorScaleX(*(QW *)&axis, scale.m_q);
    }
}
}
