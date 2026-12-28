/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jtview.h"
struct GOAL;

void Goal_Activate(struct GOAL *pgoal);
void GoalPartnerFollow_SetState(struct GOALPARTNERFOLLOW *pgoal, int state);

void GoalPartnerFollow_Activate(struct GOALPARTNERFOLLOW *pgoal) {
    Goal_Activate((struct GOAL *)pgoal);
    GoalPartnerFollow_SetState(pgoal, GOALPARTNERFOLLOWSTATE_Follow);
}
