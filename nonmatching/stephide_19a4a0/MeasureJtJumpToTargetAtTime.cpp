// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "vu0inline.h"
#include "sly2.h"
#include "jt.h"
#include "jmp.h"
#include "phys.h"
#include "xf.h"

extern "C" QW PosLoWorld(LO *);
extern "C" void PredictXfTransform(XF *, XF *, float, MATRIX4 *, float *);
extern "C" MATRIX4 __ml__FRC7MATRIX4T0(const MATRIX4 &, const MATRIX4 &);
extern QW g_2a2dd0;
extern float D_002BF910;

/* The position after `dt`, taking the mean of the velocities at both ends */
static inline VectorHolder PredictPosition(QW pos, QW velocity, QW velocityNext, float dt)
{
    VectorHolder halfStep = VectorHolderFromFloat(dt * 0.5f);
    VectorHolder posNext;
    posNext.m_q = ScaleAddTwoX(pos, velocity, halfStep.m_q, velocityNext, halfStep.m_q);
    return posNext;
}

static inline QW VelocityAfter(QW velocity, const QW &acceleration, float dt)
{
    VectorHolder step = VectorHolderFromFloat(dt);
    return ScaleAddX(velocity, acceleration, step.m_q);
}

/* The velocity after a step under gravity and a push */
static inline QW AddGravityAndPush(QW velocity, const QW &gravity, QW push, QW step)
{
    return ScaleAddTwoX(velocity, gravity, step, push, step);
}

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

static inline float GMin(float a, float b)
{
    return a <? b;
}

/* a point read through a reference, taken through a transform */
static inline QW TransformPointFrom(const QW &pos, const MATRIX4 &mat)
{
    return TransformPoint(pos, mat.row[0], mat.row[1], mat.row[2], mat.row[3]);
}

extern "C" void MeasureJtJumpToTargetAtTime(JMP *pjmp, LO *ploTarget, QW posLocal, float *pmeasure, QW *ppos, QW *pvTarget, float dt)
{
    union { QW q; float f[4]; } dpos;
    MATRIX4 matPredicted;
    MATRIX4 matLocal;
    QW velocityNext;
    QW posJt = PosLoWorld(pjmp->pjt);
    QW velocity = pjmp->pjt->GetVelocityVec();
    velocityNext = VelocityAfter(velocity, pjmp->pjt->pphys->dvGravity, dt);
    VectorHolder posPredicted;
    posPredicted = PredictPosition(posJt, velocity, velocityNext, dt);

    PredictXfTransform((XF *)ploTarget->Slot32(&matLocal), 0, dt, &matPredicted, 0);
    matPredicted = __ml__FRC7MATRIX4T0(matPredicted, matLocal);
    dpos.q = VectorSubByReference(TransformPointFrom(posLocal, matPredicted), posPredicted.m_q);

    float radius = pjmp->pjt->field_0x1020;
    float distanceSquared = LaneXMoved(SquaredLength(dpos.q));
    if (distanceSquared < radius * radius) {
        if (pmeasure)
            *pmeasure = Sqrt(distanceSquared) - radius;
        if (ppos)
            *ppos = posPredicted.m_q;
    } else {
        float z = __builtin_fabsf(dpos.f[2]);
        if (radius < z || dt == 0.0f) {
            if (pmeasure)
                *pmeasure = z + 1010000.0f;
            if (ppos)
                *ppos = posJt;
        } else {
            dpos.f[2] = 0.0f;
            float distance = NormalizeOrFallback(&dpos.q, &dpos.q, &g_2a2dd0);
            float miss = distance - Sqrt(pjmp->pjt->field_0x1020 * pjmp->pjt->field_0x1020 - z * z);
            QW push = VectorScaleX(dpos.q, VectorHolderFromFloat((miss + miss) / (dt * dt)).m_q);
            VectorHolder step = VectorHolderFromFloat(dt);
            velocityNext = AddGravityAndPush(velocity, pjmp->pjt->pphys->dvGravity, push, step.m_q);
            if (pmeasure)
                *pmeasure = GMin((D_002BF910 + D_002BF910) * miss / dt, 1000000.0f);
            if (ppos)
                *ppos = PredictPosition(posJt, velocity, velocityNext, dt).m_q;
        }
    }
    if (pvTarget)
        *pvTarget = velocityNext;
}
