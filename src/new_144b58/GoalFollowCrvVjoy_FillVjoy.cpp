// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "joy.h"
#include "jt.h"
#include "clq.h"
#include "clock.h"
#include "vu0inline.h"
#include "ps2inline.h"

extern "C" {
void Goal_FillVjoy(GOAL *goal, JOY *vjoy);
struct LO;
s128 PosLoWorld(LO *plo);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
float atan2f(float, float);
extern QW g_2a2dc0;
extern LM g_2bbb60;
extern CLQ D_FLT_002BD2E0;
extern float D_FLT_002BD2F0;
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

static inline float EvaluateClq(CLQ *pclq, float g)
{
    return pclq->g0 + g * (pclq->g1 + g * pclq->g2);
}

static inline float XyDistance(QW first, QW second)
{
    return LaneX(SqrtX(SquaredLengthXy(VectorSub(first, second))));
}

extern "C" void GoalFollowCrvVjoy_FillVjoy(GOALFOLLOWCRVVJOY *pgoal, JOY *pjoy)
{
    Goal_FillVjoy(pgoal, pjoy);
    switch (pgoal->state) {
    case 0:
    case 1:
        break;
    default:
        return;
    }

    QW posGoal = pgoal->posGoal;
    QW delta = VectorSub(posGoal, PosLoWorld(pgoal->pstep));
    QW up = g_2a2dc0;
    QW flat = VectorSub(delta, VectorScaleX(up, DotProduct(delta, up)));
    float speed = GLimitLm(&g_2bbb60, EvaluateClq(&D_FLT_002BD2E0, LaneX(SqrtX(SquaredLengthXy(flat)))));
    if (speed > 0.0f) {
        pjoy->uStick = speed * pgoal->field_0xD0;
        pjoy->radStick = atan2f(LaneYInGeneralRegister(flat), LaneX(flat));
    }
    if (pgoal->field_0xCC != 0)
        pjoy->grfbtn |= JOYBTN_R1;
    if (pgoal->pjoy != 0) {
        if (pgoal->tDelay < g_2dded0.t - pgoal->tState) {
            JT *pjt = (JT *)pgoal->pjoy->field_0x7C;
            int fCopy = 1;
            int fFar = D_FLT_002BD2F0 < XyDistance(PosLoWorld(pgoal->pstep), PosLoWorld(pjt));
            if (fFar)
                pjoy->grfbtn |= JOYBTN_R1;
            if (FIsBasicDerivedFrom(pjt, CID_JT))
                fCopy = pjt->Slot89() != 0;
            if (fCopy) {
                pjoy->grfbtn |= pgoal->pjoy->grfbtn & pgoal->grfbtnCopy;
                UpdateVjoyPressTimes(pjoy);
            }
        }
    }
}
