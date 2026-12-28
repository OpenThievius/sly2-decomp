// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "jt.h"
#include "joy.h"
#include "sly2.h"
#include "clock.h"
#include "vu0inline.h"
#include "ps2inline.h"

extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
void Goal_FillVjoy(GOAL *, JOY *);
float atan2f(float, float);
extern const LM g_2a4e58;
}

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

extern "C" void GoalPartnerAttackSly_FillVjoy(GOALPARTNERATTACK *pgoal, JOY *pjoy)
{
    Goal_FillVjoy(pgoal, pjoy);
    switch (pgoal->state) {
    case GOALPARTNERATTACKSTATE_Approach: {
        QW posTarget = PosLoWorld(pgoal->ploTarget);
        QW delta = VectorSub(posTarget, PosLoWorld(pgoal->pstep));
        pjoy->uStick = 1.0f;
        pjoy->radStick = atan2f(LaneYInGeneralRegister(delta), LaneX(delta));
        break;
    }
    case GOALPARTNERATTACKSTATE_Attack: {
        QW posTarget = PosLoWorld(pgoal->ploTarget);
        QW delta = VectorSub(posTarget, PosLoWorld(pgoal->pstep));
        pjoy->uStick = 1.0f;
        pjoy->radStick = atan2f(LaneYInGeneralRegister(delta), LaneX(delta));
        if (g_2dded0.t - pgoal->tState < 0.1f) {
            pjoy->grfbtn |= JOYBTN_Square;
            UpdateVjoyPressTimes(pjoy);
        }
        break;
    }
    case GOALPARTNERATTACKSTATE_Jump: {
        QW posTarget = PosLoWorld(pgoal->ploTarget);
        VectorHolder delta;
        delta.m_q = VectorSub(posTarget, PosLoWorld(pgoal->pstep));
        CLQ_146B18 clq = {{-0.25f, 0.0015624999f}};
        LM lm = g_2a4e58;
        pjoy->uStick = GLimitLm(&lm, GEvaluateClq(&clq.v, LaneX(SqrtX(SquaredLengthXy(delta.m_q)))));
        pjoy->radStick = atan2f(LaneYInGeneralRegister(delta.m_q), LaneX(delta.m_q));
        if (g_2dded0.t - pgoal->tState < 0.1f && ((JT *)pgoal->pstep)->jmpState == -1) {
            pjoy->grfbtn |= JOYBTN_Cross;
            UpdateVjoyPressTimes(pjoy);
        }
        break;
    }
    case GOALPARTNERATTACKSTATE_JumpAttack: {
        QW posTarget = PosLoWorld(pgoal->ploTarget);
        QW delta = VectorSub(posTarget, PosLoWorld(pgoal->pstep));
        pjoy->uStick = 1.0f;
        pjoy->radStick = atan2f(LaneYInGeneralRegister(delta), LaneX(delta));
        if (g_2dded0.t - pgoal->tState < 0.1f) {
            pjoy->grfbtn |= JOYBTN_Square;
            UpdateVjoyPressTimes(pjoy);
        }
        break;
    }
    }
}
