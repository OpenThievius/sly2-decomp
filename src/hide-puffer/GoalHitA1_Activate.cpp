// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
extern "C" {
void GoalHit_Activate(GOALHIT *pgoal);
void bevy_camera_follow_activity(void *mgr, int event, void *arg);
void SetSensorLoState(void *psensor, void *plo, s32 sensorState);
s32 ItakFromGrftak(u32 mask);
extern char g_jobmgr[];

void GoalHitA1_Activate(GOALHIT *pgoal) {
    ANIMREF *panimref = ((STEPGUARD *)pgoal->pstep)->aarefB + ItakFromGrftak(pgoal->args.grfHit);
    pgoal->panimref = panimref;
    if (panimref->kind == -1) {
        pgoal->panimref = 0;
    }
    GoalHit_Activate(pgoal);
    bevy_camera_follow_activity(g_jobmgr, 0x15, (STEPGUARD *)pgoal->pstep);
    SetSensorLoState(((STEPGUARD *)pgoal->pstep)->psensor, pgoal->args.arg, 2);
}

}
