/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jtview.h"

void GoalFollowCrv_Activate(struct GOALFOLLOWCRV* goal);
struct JTVJOY;
void SetJtVjoyAnchor(struct JTVJOY *self, QW posNew);

void GoalFollowCrvVjoy_Activate(struct GOALFOLLOWCRVVJOY *pgoal) {
    GoalFollowCrv_Activate((struct GOALFOLLOWCRV *)pgoal);
    SetJtVjoyAnchor((struct JTVJOY *)GOAL_JT(pgoal)->vjoy, pgoal->posGoal);
}
