/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goalpost.h"


void Goal_Deactivate(struct GOAL *goal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);
void func_00155788(struct GOALPOSTRUN *pgoal, int state);
void SetGuardAlertObject(struct STEPGUARD *pguard, struct LO *ptarget);

/* GoalPostRun_Deactivate */
void func_00155598(struct GOALPOSTRUN *pgoal)
{
    Goal_Deactivate((struct GOAL *)pgoal);
    func_00155788(pgoal, -1);
    RemoveGuardSgs(pgoal->pstep, 0x22);
    SetGuardAlertObject(pgoal->pstep, 0);
}
