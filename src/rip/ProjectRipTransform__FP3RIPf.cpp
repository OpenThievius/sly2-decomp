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

extern "C" void ProjectRipTransform__FP3RIPf(RIP *rip, float)
{
    QW *angular = (QW *)((char *)rip + 0xD0);
    if (!FIsZeroW__FP6VECTOR(*angular)) {
        float damping = *(float *)((char *)rip + 0xE4);
        QW scaled = VectorScaleX(*angular, VectorHolderFromFloat(1.0f + damping * g_2dded0.dt).m_q);
        *angular = scaled;
        float speed = LaneX(SqrtX(SquaredLength(scaled)));
        if (speed > 0.0001f) {
            VECTORQW axis;
            axis.q = ScaleByReciprocalX(scaled, VectorHolderFromFloat(speed).m_q);
            MATRIX3Q product;
            MATRIX3Q rotation = LoadRotateMatrixRad(axis.q, speed * g_2dded0.dt);
            RotateMatrix3(&product, rotation, *(MATRIX3Q *)&rip->field_0x40);
            *(MATRIX3Q *)&rip->field_0x40 = product;
        }
    }
    rip->posPrev = rip->pos;
    int moving = 0;
    if (!FIsZeroV__FP6VECTOR(rip->field_0x90) || !FIsZeroDv__FP6VECTOR(rip->field_0xA0))
        moving = 1;
    if (moving) {
        rip->field_0x90 = TransformPointByMatrix(rip->field_0x90, CalculateEmitdvMatrix((EMITDV *)&rip->field_0xA0));
        rip->pos = ScaleAddX(rip->pos, rip->field_0x90, VectorHolderFromMemory(g_2dded0.dt).m_q);
    }
}
