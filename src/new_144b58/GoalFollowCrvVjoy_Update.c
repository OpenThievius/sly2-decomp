/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jtview.h"

void GoalFollowCrv_Update(struct GOALFOLLOWCRVVJOY *pgoal);
void SetJtVjoyAnchor(u8 *pvjoy, QW posGoal);

void GoalFollowCrvVjoy_Update(struct GOALFOLLOWCRVVJOY *pgoal) {
    GoalFollowCrv_Update(pgoal);
    SetJtVjoyAnchor(GOAL_JT(pgoal)->vjoy, pgoal->posGoal);
}
