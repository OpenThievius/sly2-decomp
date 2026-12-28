// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"

extern "C" void Goal_Activate(GOAL *pgoal);
extern "C" void GoalIdle_SetState(GOALIDLE *, int);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" void FindClosestScriptCmd(void *, QW, void *);
extern "C" int func_00209098(STEPGUARD *);
extern "C" void GoalIdle_Activate(GOALIDLE *pgoal)
{
    Goal_Activate(pgoal);
    STEPGUARD *pguard = (STEPGUARD *)pgoal->pstep;
    if (pguard->field_0x2E8 != 0) {
        pgoal->pscript = (void *)pguard->field_0x2E8;
    } else if (pguard->grf & 2) {
        pgoal->pscript = pguard->field_0x2EC;
    } else {
        pgoal->pscript = 0;
        GoalIdle_SetState(pgoal, 2);
        return;
    }
    if (*(int *)((STEPGUARD *)pgoal->pstep)->scratch != 0) {
        QW position = PosLoWorld(pgoal->pstep);
        FindClosestScriptCmd(pgoal->pscript, position, ((STEPGUARD *)pgoal->pstep)->scratch);
    }
    if (func_00209098((STEPGUARD *)pgoal->pstep))
        GoalIdle_SetState(pgoal, 3);
    else
        GoalIdle_SetState(pgoal, 0);
}
