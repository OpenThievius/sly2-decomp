/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"

s32 GoalGoto_FArrived(struct GOALGOTO *pgoal);
void GoalFollowCurve_Advance(struct GOALFOLLOWCURVE *pgoal, s32 force);
void Goal_Update(struct GOAL *pgoal);

void GoalFollowCurve_Update(struct GOALFOLLOWCURVE *pgoal) {
    Goal_Update(pgoal);
    if (GoalGoto_FArrived(pgoal->pgoalChild) != 0) {
        GoalFollowCurve_Advance(pgoal, 0);
    }
}
