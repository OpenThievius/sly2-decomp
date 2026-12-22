// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "joy.h"
#include "jt.h"
#include "clq.h"
#include "clock.h"
#include "vu0inline.h"
#include "ps2inline.h"

extern "C" {
void Goal_FillVjoy(GOALFOLLOWCRVVJOY *, JOY *);
QW PosLoWorld(void *);
int FIsBasicDerivedFrom(void *, int);
void UpdateVjoyPressTimes(JOY *);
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
    if (0.0f < speed) {
        pjoy->uStick = speed * pgoal->field_0xD0;
        pjoy->radStick = atan2f(LaneYInGeneralRegister(flat), LaneX(flat));
    }
    if (*(int *)((char *)pgoal + 0xCC) != 0)
        pjoy->grfbtn |= 8;
    if (pgoal->pjoy != 0) {
        if (pgoal->tDelay < g_2dded0.t - pgoal->tState) {
            JT *pjt = (JT *)pgoal->pjoy->field_0x7C;
            int fPress = 1;
            int fFar = D_FLT_002BD2F0 < XyDistance(PosLoWorld(pgoal->pstep), PosLoWorld(pjt));
            if (fFar)
                pjoy->grfbtn |= 8;
            if (FIsBasicDerivedFrom(pjt, 0x34))
                fPress = pjt->Slot89() != 0;
            if (fPress) {
                pjoy->grfbtn |= pgoal->pjoy->grfbtn & pgoal->kind;
                UpdateVjoyPressTimes(pjoy);
            }
        }
    }
}
