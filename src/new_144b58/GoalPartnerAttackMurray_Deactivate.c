/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jtview.h"
struct GOAL;

void Goal_Deactivate(struct GOAL *goal);

void GoalPartnerAttackMurray_Deactivate(struct GOALPARTNERATTACK *pgoal) {
    Goal_Deactivate((struct GOAL *)pgoal);
    GOAL_JT(pgoal)->fFocusBusy &= ~1;
}
