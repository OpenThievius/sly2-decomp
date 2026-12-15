// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"

// Near 11: retail branches around separate script stores. GCC combines them here.
extern "C" void func_001EEF70(GOAL *);
extern "C" void GoalIdle_SetState(GOALIDLE *, int);
extern "C" QW PosLoWorld(STEP *);
extern "C" void FindClosestScriptCmd(void *, QW, void *);
extern "C" int func_00209098(STEPGUARD *);
extern "C" void GoalIdle_Activate(GOALIDLE *goal)
{
    func_001EEF70(goal);
    STEPGUARD *guard = (STEPGUARD *)goal->pstep;
    if (guard->field_0x2E8 == 0) {
        if (!(guard->grf & 2)) {
            goal->pscript = 0;
            GoalIdle_SetState(goal, 2);
            return;
        }
        goal->pscript = guard->field_0x2EC;
    } else {
        goal->pscript = (void *)guard->field_0x2E8;
    }
    if (*(int *)((STEPGUARD *)goal->pstep)->scratch != 0) {
        QW position = PosLoWorld(goal->pstep);
        FindClosestScriptCmd(goal->pscript, position, ((STEPGUARD *)goal->pstep)->scratch);
    }
    if (func_00209098((STEPGUARD *)goal->pstep))
        GoalIdle_SetState(goal, 3);
    else
        GoalIdle_SetState(goal, 0);
}
