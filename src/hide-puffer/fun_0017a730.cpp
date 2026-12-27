// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
extern "C" void func_001EEF70(void*);
extern "C" void func_0017A8C8(GOALB0 *pgoal, int state);
extern "C" void ClearGuardPathMode(STEPGUARD *pguard);
struct AIMSTATE;
extern "C" void func_0020AB68(STEPGUARD *pguard, AIMSTATE *paimstate, int lookFrom, QW vecLook);
struct SO;
extern "C" void DiscardSoXps(SO *pso);
extern "C" void func_001EEFC0(GOAL *goal);
struct SENSOR;
extern "C" void ResetSensorStates(SENSOR *sensor);
extern "C" void func_00154038(void*, void*, int);
extern "C" QW g_2a2dd0;
extern "C" void func_0017A730(GOALB0 *pgoal)
{
    func_001EEF70(pgoal);
    func_0017A8C8(pgoal, 0);
    ClearGuardPathMode((STEPGUARD *)pgoal->pstep);
    func_0020AB68((STEPGUARD *)pgoal->pstep, 0, 0, g_2a2dd0);
    DiscardSoXps((STEPGUARD *)pgoal->pstep);
    func_001EEFC0(pgoal);
    ResetSensorStates(((STEPGUARD *)pgoal->pstep)->psensor);
    if (pgoal->phitter) {
        func_00154038(((STEPGUARD *)pgoal->pstep)->psensor, pgoal->phitter, 2);
    }
}
