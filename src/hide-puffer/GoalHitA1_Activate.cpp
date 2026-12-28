// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
extern "C" {
struct JOBMGR;
void GoalHit_Activate(GOALHIT *pgoal);
void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
void SetSensorLoState(SENSOR *sensor, LO *object, s32 state);
s32 ItakFromGrftak(u32 mask);
extern char g_jobmgr[];

void GoalHitA1_Activate(GOALHIT *pgoal) {
    ANIMREF *panimref = ((STEPGUARD *)pgoal->pstep)->aarefB + ItakFromGrftak(pgoal->args.grfHit);
    pgoal->panimref = panimref;
    if (panimref->kind == -1) {
        pgoal->panimref = 0;
    }
    GoalHit_Activate(pgoal);
    bevy_camera_follow_activity((JOBMGR *)g_jobmgr, 0x15, (STEPGUARD *)pgoal->pstep);
    SetSensorLoState(((STEPGUARD *)pgoal->pstep)->psensor, (LO *)pgoal->args.arg, 2);
}

}
