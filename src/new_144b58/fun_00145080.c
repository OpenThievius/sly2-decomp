/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jtview.h"
struct GOAL;

void Goal_Activate(struct GOAL *pgoal);
void GoalPartnerFollow_SetState(struct GOALPARTNERFOLLOW *pgoal, s32 state);

void func_00145080(struct GOALPARTNERFOLLOW *pgoal) {
    Goal_Activate((struct GOAL *)pgoal);
    GoalPartnerFollow_SetState(pgoal, GOALPARTNERFOLLOWSTATE_Follow);
}
