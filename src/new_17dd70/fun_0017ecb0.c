/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"

s32 GoalGoto_FArrived(struct GOAL *pgoal);
void func_0017ECF0(struct GOALFOLLOWCURVE *pgoal, s32 force);
void Goal_Update(struct GOALFOLLOWCURVE *pgoal);

void func_0017ECB0(struct GOALFOLLOWCURVE *pgoal) {
    Goal_Update(pgoal);
    if (GoalGoto_FArrived(pgoal->pgoalChild) != 0) {
        func_0017ECF0(pgoal, 0);
    }
}
