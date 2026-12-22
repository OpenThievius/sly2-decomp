// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"
#include "slotso.h"
#include "goals.h"
#include "vu0inline.h"
#include "ps2inline.h"
extern "C" QW PosLoWorld(void *);
extern "C" void SetStepRadTargetDir(void *, QW);
extern "C" float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
extern "C" SMP D_002BF418;
extern "C" float g_2bf414, g_2dded4;
extern "C" QW g_2a2da0;

static inline float NormalizeOrFallback(QW *presult, QW *pvector, const QW *pfallback)
{
    QW vector = *pvector;
    QW length = SqrtX(SquaredLength(vector));
    if (LaneXMoved(length) < 0.0001f)
        *presult = *pfallback;
    else
        *presult = ScaleByReciprocalX(vector, length);
    return LaneXMoved(length);
}

extern "C" void func_0018E1E0(JT *jt)
{
    VECTORQW direction;
    MATRIX3Q scaled;
    MATRIX3Q inverse;
    float velocity;
    QW target = PosLoWorld(jt->field_0x10DC);
    QW position = PosLoWorld(jt);
    direction.q = VectorSub(target, position);
    float distance = NormalizeOrFallback(&direction.q, &direction.q, &g_2a2da0);
    SetStepRadTargetDir(jt, direction.q);
    GSmooth__FfffP3SMPPf(distance, g_2bf414, g_2dded4 * 0.5f, &D_002BF418, &velocity);
    InvertMatrix3(&inverse, &jt->matHeading);
    VectorHolder scale = VectorHolderFromMemory(velocity); // retail: lw rX,off(rY); qmtc2.ni rX
    scaled.row[0] = VectorScaleX(inverse.row[0], scale.m_q);
    scaled.row[1] = VectorScaleX(inverse.row[1], scale.m_q);
    scaled.row[2] = VectorScaleX(inverse.row[2], scale.m_q);
    jt->velGoal = TransformVectorRowsFirst(direction.q, scaled.row[0], scaled.row[1], scaled.row[2]);
}
