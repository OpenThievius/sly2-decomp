// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "stepguard.h"
#include "goals.h"
extern "C" {
void Goal_Deactivate(GOAL *goal);
void RemoveGuardSgs(STEPGUARD *guard, s32 sgs);
void ResetSensorStates(SENSOR *sensor);
void GoalFlee_SetState(GOALFLEE *, int);
void SetGuardAlertObject(struct STEPGUARD *pguard, struct BASIC *pbasicAlert);

void GoalFlee_Deactivate(GOALFLEE *pgoal) {
    Goal_Deactivate(pgoal);
    GoalFlee_SetState(pgoal, -1);
    ResetSensorStates(((STEPGUARD *)pgoal->pstep)->psensor);
    SetGuardAlertObject((STEPGUARD *)pgoal->pstep, 0);
    RemoveGuardSgs((STEPGUARD *)pgoal->pstep, 0x2B);
}

}
