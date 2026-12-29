// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "stepguard.h"
#include "goal.h"
extern "C" void GoalAnim_Deactivate(struct GOALANIM *goal);
extern "C" void GoalTrack_Deactivate(GOAL *pgoal)
{
    GoalAnim_Deactivate((GOALANIM *)pgoal);
    ((STEPGUARD *)pgoal->pstep)->fFlag = 0;
}
