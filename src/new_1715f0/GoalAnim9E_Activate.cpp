// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
extern "C" QW g_2a2dd0;
extern "C" void GoalAnim_Activate(GOALANIM *);
extern "C" s32 FIsGuardInSgs(struct STEPGUARD *pguard, s32 sgs);
struct AIMSTATE;
extern "C" void SetGuardAimState(STEPGUARD *pguard, AIMSTATE *paimstate, int lookFrom, QW vecLook);
extern "C" void ResetSensorStates(SENSOR *);
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" void GoalAnim9E_Activate(GOALANIM *pgoal)
{
    GoalAnim_Activate(pgoal);
    if (FIsGuardInSgs(((STEPGUARD *)pgoal->pstep), 1)) {
        SetGuardAimState(((STEPGUARD *)pgoal->pstep), 0, 0, g_2a2dd0);
        ResetSensorStates(((STEPGUARD *)pgoal->pstep)->psensor);
        LO *ptarget = (LO *)((STEPGUARD *)pgoal->pstep)->field_0xFCC;
        if (ptarget != 0)
            pgoal->ptarget = ptarget;
    }
    SetXfKind(((STEPGUARD *)pgoal->pstep), ((STEPGUARD *)pgoal->pstep)->pxfLinear, 1);
    if (pgoal->ptarget == 0) {
        SetXfKind(((STEPGUARD *)pgoal->pstep), ((STEPGUARD *)pgoal->pstep)->pxfAngular, 1);
    }
}
