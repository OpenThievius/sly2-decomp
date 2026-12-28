/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
struct GOAL;
struct GOALFOLLOWROUTE;

void GoalFollowRoute_SetState(struct GOALFOLLOWROUTE *pgoal, int newState);
void Goal_MarkInactive(struct GOAL *goal);

void GoalFollowRoute_NextWaypoint(struct GOALFOLLOWROUTE *pgoal) {
    pgoal->index += 1;
    if (pgoal->index < pgoal->proute->cwaypoint) {
        GoalFollowRoute_SetState(pgoal, -1);
        GoalFollowRoute_SetState(pgoal, 0);
        return;
    }
    GoalFollowRoute_SetState(pgoal, -1);
    Goal_MarkInactive(pgoal);
}
