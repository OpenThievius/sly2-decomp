// SPDX-License-Identifier: GPL-3.0-or-later
#include "goalpost.h"
extern "C" {
void GoalPostRun_SetState(GOALPOSTRUN *, s32);
POSTPAIR *GoalPostRun_PpostChoose(GOALPOSTRUN *);
void Goal_Activate(GOAL *pgoal);
void SetGuardAlertObject(STEPGUARD *pguard, struct BASIC *pbasicAlert);

/* GoalPostRun_Activate */
void GoalPostRun_Activate(GOALPOSTRUN *pgoal)
{
    Goal_Activate(pgoal);
    SetGuardAlertObject(GOAL_GUARD(pgoal), pgoal->ptarget);
    STEPGUARDPOSTS *pguard = (STEPGUARDPOSTS *)pgoal->pstep;
    if ((pguard->tickPick - pguard->field_0x33C) >= 0x5A) {
        pgoal->ppost = GoalPostRun_PpostChoose(pgoal);
    }
    if (pgoal->ppost != 0) {
        GoalPostRun_SetState(pgoal, 0);
        return;
    }
    GoalPostRun_SetState(pgoal, 1);
}
}
