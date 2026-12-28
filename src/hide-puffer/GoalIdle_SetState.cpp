// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
#include "clock.h"
#include "goal.h"
extern "C" {
void SaveGuardScriptState(GOAL *pgoalChild, u8 *scratch);
struct GOAL *PushStepGoal(STEP *pstep, s32 type);
void SetGuardScript(GOAL *pscriptGoal, void *pscript, int flags, u8 *scratch);
void GoalIdle_RollScriptLimit(GOALIDLE *);
void GoalIdle_RollWaitLimit(GOALIDLE *);
}
extern const float D_002A5590;
extern "C" void GoalIdle_SetState(GOALIDLE *pgoal, int state)
{
    if (state == pgoal->state)
        return;
    if (pgoal->state == 0)
        SaveGuardScriptState(pgoal->pgoalChild, ((STEPGUARD *)pgoal->pstep)->scratch);
    Goal_Pop(&pgoal->pgoalChild);
    pgoal->state = state;
    pgoal->tState = g_2dded0.t;
    switch (state) {
    case 1:
    case 2: {
        GOAL *panim = PushStepGoal(pgoal->pstep, GOALCID_Anim9E);
        panim->Activate();
        GoalIdle_RollWaitLimit(pgoal);
        pgoal->tScriptLimit = D_002A5590;
        break;
    }
    case 0: {
        GOAL *pscriptGoal = PushStepGoal(pgoal->pstep, GOALCID_Script);
        SetGuardScript(pscriptGoal, pgoal->pscript, 0, ((STEPGUARD *)pgoal->pstep)->scratch);
        pscriptGoal->Activate();
        GoalIdle_RollScriptLimit(pgoal);
        pgoal->tWaitLimit = D_002A5590;
        break;
    }
    case 3: {
        GOALANIM *panim = (GOALANIM *)PushStepGoal(pgoal->pstep, GOALCID_Anim9E);
        panim->sgs = 1;
        panim->Activate();
        break;
    }
    }
}
