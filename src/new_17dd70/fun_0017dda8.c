/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"

void Goal_Activate(struct GOALFLEE *pgoal);
void GoalFlee_SetState(struct GOALFLEE *pgoal, s32 newState);
void SetGuardAlertObject(struct STEPGUARD *pguard, struct LO *ptarget);

void func_0017DDA8(struct GOALFLEE *pgoal) {
    Goal_Activate(pgoal);
    GoalFlee_SetState(pgoal, 0);
    SetGuardAlertObject(pgoal->pstep, pgoal->ptarget);
}
