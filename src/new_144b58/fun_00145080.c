/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jtview.h"

void Goal_Activate(struct GOALPARTNERFOLLOW *pgoal);
void GoalPartnerFollow_SetState(struct GOALPARTNERFOLLOW *pgoal, s32 state);

void func_00145080(struct GOALPARTNERFOLLOW *pgoal) {
    Goal_Activate(pgoal);
    GoalPartnerFollow_SetState(pgoal, GOALPARTNERFOLLOWSTATE_Follow);
}
