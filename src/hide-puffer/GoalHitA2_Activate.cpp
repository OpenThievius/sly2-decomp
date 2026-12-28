// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
#include "jobmgr.h"
struct CAM;
extern JOBMGR g_jobmgr;
extern "C" int ItakFromGrftak(unsigned mask);
extern "C" void GoalHit_Activate(GOALHIT *);
extern "C" void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
extern "C" void SetSensorLoState(struct SENSOR *sensor, struct LO *object, s32 state);
extern "C" void GoalHitA2_Activate(GOALHIT *pgoal)
{
    int ianim = ItakFromGrftak(pgoal->args.grfHit);
    ANIMREF *panimref = &((STEPGUARD *)pgoal->pstep)->aarefA[ianim];
    pgoal->panimref = panimref;
    if (panimref->kind == -1)
        pgoal->panimref = 0;
    GoalHit_Activate(pgoal);
    bevy_camera_follow_activity(&g_jobmgr, 0x15, (STEPGUARD *)pgoal->pstep);
    SetSensorLoState(((STEPGUARD *)pgoal->pstep)->psensor, (struct LO *)pgoal->args.arg, 2);
    LO *plo = ((STEPGUARD *)pgoal->pstep)->field_0xFEC;
    if (plo)
        plo->Add();
}
