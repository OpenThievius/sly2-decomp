// SPDX-License-Identifier: GPL-3.0-or-later
#include "goal.h"
#include "jt.h"
#include "joy.h"
#include "sly2.h"
#include "clock.h"
#include "vu0inline.h"
#include "ps2inline.h"

extern "C" {
QW PosLoWorld(void *);
void Goal_FillVjoy(GOAL *, JOY *);
void UpdateVjoyPressTimes(JOY *);
float atan2f(float, float);
extern const LM g_2a4e58;
}

/* A goal that steers its actor to a target with a virtual joystick */
struct GOALAPPROACHVJOY : GOAL {
    /* 0x30 */ s32 state;
    /* 0x34 */ f32 tState; /* when the state began */
    /* 0x38 */ LO *ptarget;
};

/* a quadratic held in a quadword, as a CRef's (include/crefboxes.h, DivideScriptValues) */
union CLQ_146B18 {
    VECTOR v;
    QW q;
};

/* x + g * (y + g * z) */
static inline float GEvaluateClq(VECTOR *pclq, float g)
{
    return pclq->x + g * (pclq->y + g * pclq->z);
}

static inline float GLimitLm(LM *plm, float g)
{
    float gMin = plm->gMin;
    float gMax = plm->gMax;
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}

extern "C" void func_00146B18(GOALAPPROACHVJOY *pgoal, JOY *pjoy)
{
    Goal_FillVjoy(pgoal, pjoy);
    switch (pgoal->state) {
    case 1: {
        QW posTarget = PosLoWorld(pgoal->ptarget);
        QW delta = VectorSub(posTarget, PosLoWorld(pgoal->pstep));
        pjoy->uStick = 1.0f;
        pjoy->radStick = atan2f(LaneYInGeneralRegister(delta), LaneX(delta));
        break;
    }
    case 2: {
        QW posTarget = PosLoWorld(pgoal->ptarget);
        QW delta = VectorSub(posTarget, PosLoWorld(pgoal->pstep));
        pjoy->uStick = 1.0f;
        pjoy->radStick = atan2f(LaneYInGeneralRegister(delta), LaneX(delta));
        if (g_2dded0.t - pgoal->tState < 0.1f) {
            pjoy->grfbtn |= 0x80;
            UpdateVjoyPressTimes(pjoy);
        }
        break;
    }
    case 3: {
        QW posTarget = PosLoWorld(pgoal->ptarget);
        VectorHolder delta;
        delta.m_q = VectorSub(posTarget, PosLoWorld(pgoal->pstep));
        CLQ_146B18 clq = {{-0.25f, 0.0015624999f}};
        LM lm = g_2a4e58;
        pjoy->uStick = GLimitLm(&lm, GEvaluateClq(&clq.v, LaneX(SqrtX(SquaredLengthXy(delta.m_q)))));
        pjoy->radStick = atan2f(LaneYInGeneralRegister(delta.m_q), LaneX(delta.m_q));
        if (g_2dded0.t - pgoal->tState < 0.1f && ((JT *)pgoal->pstep)->jmpState == -1) {
            pjoy->grfbtn |= 0x40;
            UpdateVjoyPressTimes(pjoy);
        }
        break;
    }
    case 4: {
        QW posTarget = PosLoWorld(pgoal->ptarget);
        QW delta = VectorSub(posTarget, PosLoWorld(pgoal->pstep));
        pjoy->uStick = 1.0f;
        pjoy->radStick = atan2f(LaneYInGeneralRegister(delta), LaneX(delta));
        if (g_2dded0.t - pgoal->tState < 0.1f) {
            pjoy->grfbtn |= 0x80;
            UpdateVjoyPressTimes(pjoy);
        }
        break;
    }
    }
}
