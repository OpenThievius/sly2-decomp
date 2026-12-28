// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
extern "C" {
void ClearGuardPathMode(STEPGUARD *pguard);
void GoalAnimLeap_SetState(GOALGRAB *pgoal, int state);
struct SENSOR;
struct LO;
void SetSensorLoState(SENSOR *sensor, LO *object, s32 state);
void GoalAnim_Activate(GOALANIM *goal);
void Goal_MarkActive(GOAL *pgoal);
struct AIMSTATE;
void SetGuardAimState(STEPGUARD *pguard, AIMSTATE *paimstate, int lookFrom, QW vecLook);
extern QW g_2a2dd0;

void GoalGrab_Activate(GOALGRAB *pgoal) {
    GoalAnim_Activate(pgoal);
    SetGuardAimState((STEPGUARD *)pgoal->pstep, 0, 0, g_2a2dd0);
    ClearGuardPathMode((STEPGUARD *)pgoal->pstep);
    GoalAnimLeap_SetState(pgoal, 0);
    Goal_MarkActive(pgoal);
    SetSensorLoState(((STEPGUARD *)pgoal->pstep)->psensor, pgoal->psoHeld, 2);
}

}
