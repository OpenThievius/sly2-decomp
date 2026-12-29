/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "clock.h"
#include "jtview.h"
struct GOAL;

void Goal_MarkActive(struct GOAL *goal);
void Goal_MarkInactive(struct GOAL *goal);

void GoalPartnerAttackMurray_SetState(struct GOALPARTNERATTACK *pgoal, s32 state) {
    s32 stateOld = pgoal->state;
    if (state != stateOld) {
        if (stateOld == GOALPARTNERATTACKSTATE_Attack) {
            Goal_MarkInactive((struct GOAL *)pgoal);
        }
        pgoal->state = state;
        pgoal->tState = g_2dded0.t;
        if (state == GOALPARTNERATTACKSTATE_Attack) {
            Goal_MarkActive((struct GOAL *)pgoal);
        }
    }
}
