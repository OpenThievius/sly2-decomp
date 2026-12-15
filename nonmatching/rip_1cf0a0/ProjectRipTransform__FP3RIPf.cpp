// SPDX-License-Identifier: GPL-3.0-or-later
#include "rip.h"
#include "emitter.h"
#include "sly2.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "ps2inline.h"
extern "C" {
int FIsZeroW__FP6VECTOR(QW);
int FIsZeroV__FP6VECTOR(QW);
int FIsZeroDv__FP6VECTOR(QW);
MATRIX3Q LoadRotateMatrixRad(QW, float);
MATRIX4 CalculateEmitdvMatrix(EMITDV *);
struct RipClock { float t, dt; };
extern RipClock g_2dded0;
}
extern "C" int ProjectRipTransform__FP3RIPf(RIP *rip, float)
{
    QW *angular = (QW *)((char *)rip + 0xD0);
    if (!FIsZeroW__FP6VECTOR(*angular)) {
        float damping = *(float *)((char *)rip + 0xE4);
        *angular = VectorScaleX(*angular, VectorFromFloat(1.0f + damping * g_2dded0.dt));
        QW speed = SqrtX(SquaredLength(*angular));
        float angle = LaneX(speed);
        if (angle > 0.0001f) {
            QW axis = ScaleByReciprocalX(*angular, speed);
            MATRIX3Q rotation = LoadRotateMatrixRad(axis, angle * g_2dded0.dt);
            QW row0 = TransformVectorRowsFirst(rip->field_0x40, rotation.row[0], rotation.row[1], rotation.row[2]);
            QW row1 = TransformVectorRowsFirst(rip->field_0x50, rotation.row[0], rotation.row[1], rotation.row[2]);
            QW row2 = TransformVectorRowsFirst(rip->field_0x60, rotation.row[0], rotation.row[1], rotation.row[2]);
            rip->field_0x40 = row0;
            rip->field_0x50 = row1;
            rip->field_0x60 = row2;
        }
    }
    rip->posPrev = rip->pos;
    int moving = !FIsZeroV__FP6VECTOR(rip->field_0x90) || !FIsZeroDv__FP6VECTOR(rip->field_0xA0);
    if (moving) {
        MATRIX4 matrix = CalculateEmitdvMatrix((EMITDV *)&rip->field_0xA0);
        rip->field_0x90 = TransformPoint(rip->field_0x90, matrix.row[0], matrix.row[1], matrix.row[2], matrix.row[3]);
        rip->pos = ScaleAddX(rip->posPrev, rip->field_0x90, VectorFromFloat(g_2dded0.dt));
    }
    return moving;
}
