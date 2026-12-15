// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"
#include "slotso.h"
#include "vu0inline.h"
#include "ps2inline.h"
extern "C" QW PosLoWorld(void *);
extern "C" void SetStepRadTargetDir(void *, QW);
extern "C" float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
extern "C" SMP D_002BF418;
extern "C" float g_2bf414, g_2dded4;
extern "C" QW g_2a2da0;
extern "C" void func_0018E1E0(JT *jt)
{
    QW target = PosLoWorld(jt->field_0x10DC);
    QW position = PosLoWorld(jt);
    QW delta = VectorSub(target, position);
    QW length = SqrtX(SquaredLength(delta));
    float distance = LaneXMoved(length);
    QW direction;
    if (distance < 0.0001f)
        direction = g_2a2da0;
    else
        direction = ScaleByReciprocalX(delta, length);
    SetStepRadTargetDir(jt, direction);
    float step;
    GSmooth__FfffP3SMPPf(distance, g_2bf414, g_2dded4 * 0.5f, &D_002BF418, &step);
    MATRIX3Q inverse;
    InvertMatrix3(&inverse, &jt->matHeading);
    VectorHolder scale = VectorHolderFromWord(*(u32 *)&step);
    MATRIX3Q scaled;
    scaled.row[0] = VectorScaleX(inverse.row[0], scale.m_q);
    scaled.row[1] = VectorScaleX(inverse.row[1], scale.m_q);
    scaled.row[2] = VectorScaleX(inverse.row[2], scale.m_q);
    jt->velGoal = TransformVectorRowsFirst(direction, scaled.row[0], scaled.row[1], scaled.row[2]);
}
