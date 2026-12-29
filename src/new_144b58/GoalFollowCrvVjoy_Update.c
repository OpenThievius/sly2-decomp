/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jtview.h"
#include "types.h"

struct JTVJOY;
struct GOALFOLLOWCRV;
void GoalFollowCrv_Update(struct GOALFOLLOWCRV *goal);
struct JTVJOY;
void SetJtVjoyAnchor(struct JTVJOY *self, QW posNew);

void GoalFollowCrvVjoy_Update(struct GOALFOLLOWCRVVJOY *pgoal) {
    GoalFollowCrv_Update((struct GOALFOLLOWCRV *)pgoal);
    SetJtVjoyAnchor((struct JTVJOY *)GOAL_JT(pgoal)->vjoy, pgoal->posGoal);
}
