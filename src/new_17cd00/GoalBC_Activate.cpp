/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
extern "C" void Goal_Activate(GOAL *pgoal);
extern "C" GOAL *PushStepGoal(STEP *, int);
extern "C" void GoalBC_Activate(GOAL *pgoal) {
    Goal_Activate(pgoal);
    GOALANIM *panim = (GOALANIM *)PushStepGoal(GOAL_GUARD(pgoal), GOALCID_Anim);
    panim->sgs = 2;
    panim->Activate();
}
