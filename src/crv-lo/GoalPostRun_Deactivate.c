/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goalpost.h"


void Goal_Deactivate(struct GOAL *goal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);
void GoalPostRun_SetState(struct GOALPOSTRUN *pgoal, int state);
void SetGuardAlertObject(struct STEPGUARDVIEW *pguard, struct BASIC *pbasicAlert);

/* GoalPostRun_Deactivate */
void GoalPostRun_Deactivate(struct GOALPOSTRUN *pgoal)
{
    Goal_Deactivate((struct GOAL *)pgoal);
    GoalPostRun_SetState(pgoal, -1);
    RemoveGuardSgs(pgoal->pstep, 0x22);
    SetGuardAlertObject(pgoal->pstep, 0);
}
