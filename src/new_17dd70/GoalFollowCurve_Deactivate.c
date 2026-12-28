/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"

void Goal_Deactivate(struct GOAL *goal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);

void GoalFollowCurve_Deactivate(struct GOALFOLLOWCURVE *pgoal) {
    Goal_Deactivate(pgoal);
    RemoveGuardSgs(pgoal->pstep, 0x2E);
}
