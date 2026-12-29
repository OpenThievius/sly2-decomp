// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "goalpost.h"
#include "goals.h"
#include "goal.h"
extern "C" {
struct GOAL *PushStepGoal(STEP *pstep, s32 type);
}

/* GoalPostRun_SetState */
extern "C" void GoalPostRun_SetState(GOALPOSTRUN *pgoal, int state)
{
    if (state == pgoal->state)
        return;
    if (pgoal->state == 0)
        pgoal->ppost->used = 1;
    Goal_Pop(&pgoal->pgoalChild);
    pgoal->state = state;
    pgoal->tState = g_2dded0.t;
    switch (state) {
    case 0: {
        GOALPOSTWATCH *pwatch = (GOALPOSTWATCH *)PushStepGoal(GOAL_GUARD(pgoal), 0xB5);
        pwatch->ppost = pgoal->ppost;
        pwatch->ploTarget = pgoal->ptarget;
        pwatch->Activate();
        ((STEPGUARDPOSTS *)pgoal->pstep)->tickPick = GOAL_GUARD(pgoal)->field_0x33C;
        break; }
    case 1: {
        GOALNOTICE *pnotice = (GOALNOTICE *)PushStepGoal(GOAL_GUARD(pgoal), GOALCID_Notice);
        LO *ptarget = pgoal->ptarget;
        pnotice->field_0x40 = state;
        pnotice->ptarget = ptarget;
        pnotice->Activate();
        break; }
    }
}
