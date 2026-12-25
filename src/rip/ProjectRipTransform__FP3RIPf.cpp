// SPDX-License-Identifier: GPL-3.0-or-later
#include "rip.h"
#include "clock.h"
#include "emitter.h"
#include "sly2.h"
#include "goals.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "ps2inline.h"
extern "C" {
int FIsZeroW__FP6VECTOR(QW);
int FIsZeroV__FP6VECTOR(QW);
int FIsZeroDv__FP6VECTOR(QW);
MATRIX3Q LoadRotateMatrixRad(QW, float);
MATRIX4 CalculateEmitdvMatrix(EMITDV *);
}
/* v as a point transformed by mat (rotation rows, then the translation row) */
static inline QW TransformPointByMatrix(QW v, const MATRIX4 &mat)
{
    return TransformPoint(v, mat.row[0], mat.row[1], mat.row[2], mat.row[3]);
}

/* the rows of mat each rotated by the three rows of rotation, into out */
static inline void RotateMatrix3(MATRIX3Q *out, const MATRIX3Q &rotation, const MATRIX3Q &mat)
{
    MATRIX3Q result;
    out->row[0] = TransformVectorRowsFirst(mat.row[0], rotation.row[0], rotation.row[1], rotation.row[2]);
    result.row[0] = out->row[0];
    out->row[1] = TransformVectorRowsFirst(mat.row[1], rotation.row[0], rotation.row[1], rotation.row[2]);
    result.row[1] = out->row[1];
    result.row[2] = TransformVectorRowsFirst(mat.row[2], rotation.row[0], rotation.row[1], rotation.row[2]);
    out->row[2] = result.row[2];
}

/* Moves the effect one step: turns it by its spin, which its damping slows, then moves it by its velocity after the acceleration, curl and
   damping at field_0xA0 changed it. */
extern "C" void ProjectRipTransform__FP3RIPf(RIP *effect, float)
{
    QW *spin = &effect->field_0xD0;
    if (!FIsZeroW__FP6VECTOR(*spin)) {
        float spinDamping = *(float *)((char *)effect + 0xE4);
        QW spinDamped = VectorScaleX(*spin, VectorHolderFromFloat(1.0f + spinDamping * g_2dded0.dt).m_q);
        *spin = spinDamped;
        float spinRate = LaneX(SqrtX(SquaredLength(spinDamped)));
        if (spinRate > 0.0001f) {
            VECTORQW axis;
            axis.q = ScaleByReciprocalX(spinDamped, VectorHolderFromFloat(spinRate).m_q);
            MATRIX3Q turned;
            MATRIX3Q rotation = LoadRotateMatrixRad(axis.q, spinRate * g_2dded0.dt);
            RotateMatrix3(&turned, rotation, *(MATRIX3Q *)&effect->field_0x40);
            *(MATRIX3Q *)&effect->field_0x40 = turned;
        }
    }
    effect->posPrev = effect->pos;
    int moving = 0;
    if (!FIsZeroV__FP6VECTOR(effect->field_0x90) || !FIsZeroDv__FP6VECTOR(effect->field_0xA0))
        moving = 1;
    if (moving) {
        effect->field_0x90 = TransformPointByMatrix(effect->field_0x90, CalculateEmitdvMatrix((EMITDV *)&effect->field_0xA0));
        effect->pos = ScaleAddX(effect->pos, effect->field_0x90, VectorHolderFromMemory(g_2dded0.dt).m_q);
    }
}
