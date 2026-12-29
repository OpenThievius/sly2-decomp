/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
struct GOAL;

struct GOAL;
void GoalFollowRoute_NextWaypoint(struct GOALFOLLOWROUTE *pgoal);
void Goal_Activate(struct GOAL *pgoal);
void Goal_MarkActive(struct GOALFOLLOWROUTE *pgoal);

void GoalFollowRoute_Activate(struct GOALFOLLOWROUTE *pgoal) {
    Goal_Activate((struct GOAL *)pgoal);
    Goal_MarkActive(pgoal);
    GoalFollowRoute_NextWaypoint(pgoal);
}
