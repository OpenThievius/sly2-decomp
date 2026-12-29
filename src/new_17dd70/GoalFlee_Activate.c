/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
struct GOAL;

struct GOAL;
void Goal_Activate(struct GOAL *pgoal);
void GoalFlee_SetState(struct GOALFLEE *pgoal, s32 newState);
void SetGuardAlertObject(struct STEPGUARDVIEW *pguard, struct BASIC *pbasicAlert);

void GoalFlee_Activate(struct GOALFLEE *pgoal) {
    Goal_Activate((struct GOAL *)pgoal);
    GoalFlee_SetState(pgoal, 0);
    SetGuardAlertObject(pgoal->pstep, pgoal->ptarget);
}
