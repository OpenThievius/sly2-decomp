// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "alo.h"
#include "phys.h"
#include "ps2inline.h"
#include "vu0inline.h"

struct JMPMEASURE {
    JT *pjt; /* 0x0 */
};

union QWVECTOR {
    QW q;
    VECTOR v;
};

static inline QW VectorAddByReference(const QW &first, const QW &second) { return VectorAdd(first, second); }
static inline float GMin(float a, float b) { return a <? b; }
static inline float GMax(float a, float b) { return a >? b; }

extern "C" {
QW PosLoWorld(LO *);
QW VelocityXfAtPos(void *, int, QW);
int FTimeJtJumpToTarget(JMPMEASURE *, QW, QW, QW, QW, float *);
void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, QW *);
}

/* the velocity of the point `pos` of an object */
static inline QW VelocityAtPos(ALO *palo, QW pos)
{
    return VelocityXfAtPos(palo->Slot32(0), 0, pos);
}

extern "C" void MeasureJtJumpToTarget__FP2JTP6VECTORP3ALOT1T1PfT5T1T1(JMPMEASURE *pmeasure, QW vStart, ALO *palo, QW posTarget, QW vExtra,
                                                                       float *pdt, float *pscore, QW *pposEnd, QW *pvEnd)
{
    QWVECTOR posEnd, accelStart, accelEnd;
    VectorHolder lead;
    float dt;

    QW posStart = PosLoWorld(pmeasure->pjt);
    QW velTarget;
    velTarget = VelocityAtPos(palo, posTarget);
    QW velEnd = velTarget;
    if (!FTimeJtJumpToTarget(pmeasure, posStart, vStart, posTarget, velTarget, &dt)) {
        float dvz = LaneZInGeneralRegister(vStart) - LaneZInGeneralRegister(velTarget);
        float dz = LaneZInGeneralRegister(posStart) - LaneZInGeneralRegister(posTarget);
        float gravity = pmeasure->pjt->pphys->gravity[2];
        float t = GMax(-dvz / gravity, 0.0f);
        float halfTime = t * 0.5f;
        dz += gravity * halfTime * t + dvz * t;
        if (pdt != 0)
            *pdt = t;
        if (pscore != 0)
            *pscore = 1010000.0f - dz;
    } else {
        float duration = dt;
        lead = VectorHolderFromFloat(GMin(0.15f, duration));
        posEnd.q = ScaleAddX(posTarget, velTarget, lead.m_q);
        velEnd = VectorAddByReference(velTarget, vExtra);
        if (pdt != 0)
            *pdt = duration;
        if (pscore != 0) {
            EvaluateBezierPos__FfffP6VECTORN63(dt, 0.0f, 1.0f, posStart, vStart, posEnd.q, velEnd, 0, 0, &accelStart.q);
            float lengthStart = LaneX(SqrtX(SquaredLengthXy(accelStart.q)));
            EvaluateBezierPos__FfffP6VECTORN63(dt, dt, 1.0f, posStart, vStart, posEnd.q, velEnd, 0, 0, &accelEnd.q);
            float lengthEnd = LaneX(SqrtX(SquaredLengthXy(accelEnd.q)));
            float lengths = lengthStart + lengthEnd;
            float halfTime = dt * 0.5f;
            *pscore = GMin(lengths * halfTime, 1000000.0f);
        }
        if (pposEnd != 0)
            *pposEnd = posEnd.q;
        if (pvEnd != 0)
            *pvEnd = velEnd;
    }
}
