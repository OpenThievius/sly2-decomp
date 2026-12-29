/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jtview.h"

struct GOAL;
void Goal_Deactivate(struct GOAL *goal);
void GoalPartnerFollow_SetState(struct GOALPARTNERFOLLOW *pgoal, s32 state);

void GoalPartnerFollow_Deactivate(struct GOALPARTNERFOLLOW *pgoal) {
    Goal_Deactivate((struct GOAL *)pgoal);
    GoalPartnerFollow_SetState(pgoal, GOALPARTNERFOLLOWSTATE_Nil);
}
