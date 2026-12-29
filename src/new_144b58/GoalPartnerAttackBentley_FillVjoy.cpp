/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "clock.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "joy.h"
#include "goals.h"

extern "C" {
struct LO;
void Goal_FillVjoy(GOAL *goal, JOY *vjoy);
s128 PosLoWorld(LO *plo);
float atan2f(float, float);
}

extern "C" void GoalPartnerAttackBentley_FillVjoy(GOALPARTNERATTACK *pgoal, JOY *pvjoy)
{
    Goal_FillVjoy(pgoal, pvjoy);
    int state = pgoal->state;
    if (state < GOALPARTNERATTACKSTATE_Jump) {
        if (state >= GOALPARTNERATTACKSTATE_Face) {
            QW posTarget = PosLoWorld(pgoal->ploTarget);
            QW posSelf = PosLoWorld((LO *)pgoal->pstep);
            QW diff = VectorSub(posTarget, posSelf);
            float speed = 1.0f;
            if (pgoal->state == GOALPARTNERATTACKSTATE_Face)
                speed = 0.1f;
            float x = LaneX(diff);
            float y = LaneX(RotateWords3(diff));
            pvjoy->uStick = speed;
            pvjoy->radStick = atan2f(y, x);
            if (pgoal->state == GOALPARTNERATTACKSTATE_Attack) {
                if (g_2dded0.t - pgoal->tState < 0.1f) {
                    pvjoy->grfbtn |= JOYBTN_Square;
                    UpdateVjoyPressTimes(pvjoy);
                }
            }
        }
    }
}
