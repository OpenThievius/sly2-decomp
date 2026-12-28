/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jtview.h"

void Goal_Deactivate(struct GOAL *goal);
void GoalPartnerFollow_SetState(struct GOALPARTNERFOLLOW *pgoal, s32 state);

void func_001450B0(struct GOALPARTNERFOLLOW *pgoal) {
    Goal_Deactivate((struct GOAL *)pgoal);
    GoalPartnerFollow_SetState(pgoal, GOALPARTNERFOLLOWSTATE_Nil);
}
