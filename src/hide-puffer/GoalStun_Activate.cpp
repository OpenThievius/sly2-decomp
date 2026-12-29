// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
extern "C" void Goal_Activate(GOAL *pgoal);
extern "C" void GoalStun_SetState(GOALB0 *pgoal, int state);
extern "C" void ClearGuardPathMode(STEPGUARD *pguard);
struct AIMSTATE;
extern "C" void SetGuardAimState(STEPGUARD *pguard, AIMSTATE *paimstate, int lookFrom, QW vecLook);
struct SO;
extern "C" void DiscardSoXps(SO *pso);
extern "C" void Goal_MarkActive(GOAL *goal);
struct SENSOR;
extern "C" void ResetSensorStates(SENSOR *sensor);
extern "C" void SetSensorLoState(struct SENSOR *sensor, struct LO *object, s32 state);
extern "C" QW g_2a2dd0;
extern "C" void GoalStun_Activate(GOALB0 *pgoal)
{
    Goal_Activate(pgoal);
    GoalStun_SetState(pgoal, 0);
    ClearGuardPathMode((STEPGUARD *)pgoal->pstep);
    SetGuardAimState((STEPGUARD *)pgoal->pstep, 0, 0, g_2a2dd0);
    DiscardSoXps((STEPGUARD *)pgoal->pstep);
    Goal_MarkActive(pgoal);
    ResetSensorStates(((STEPGUARD *)pgoal->pstep)->psensor);
    if (pgoal->phitter) {
        SetSensorLoState(((STEPGUARD *)pgoal->pstep)->psensor, (struct LO *)pgoal->phitter, 2);
    }
}
