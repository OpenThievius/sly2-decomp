/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"

void Goal_Deactivate(struct GOAL *goal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);
void GoalFollowRoute_SetState(struct GOALFOLLOWROUTE *pgoal, int newState);
void Goal_MarkInactive(struct GOAL *goal);

void GoalFollowRoute_Deactivate(struct GOALFOLLOWROUTE *pgoal) {
    Goal_Deactivate((struct GOAL *)pgoal);
    GoalFollowRoute_SetState(pgoal, -1);
    Goal_MarkInactive((struct GOAL *)pgoal);
    RemoveGuardSgs(pgoal->pstep, 0x2C);
}
