/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jtview.h"

void GoalFollowCrv_Activate(struct GOALFOLLOWCRVVJOY *pgoal);
void SetJtVjoyAnchor(u8 *pvjoy, QW posGoal);

void GoalFollowCrvVjoy_Activate(struct GOALFOLLOWCRVVJOY *pgoal) {
    GoalFollowCrv_Activate(pgoal);
    SetJtVjoyAnchor(GOAL_JT(pgoal)->vjoy, pgoal->posGoal);
}
