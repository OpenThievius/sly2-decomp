// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" {
struct GOAL *PushStepGoal(struct STEP *pstep, s32 type);
struct LO;
s128 PosLoWorld(LO *plo);
QW PosSearchGoal(GOALSEARCH *goal);
void ResetSearchTimers(GOALSEARCH *goal);
void PickSearchPoints(GOALSEARCH *goal);
void GotoNextSearchPoint(GOALSEARCH *goal);
struct GUARDHEADING;
void SetGuardHeadingRad(struct GUARDHEADING *pheading, f32 radTarget);
float atan2f(float, float);
void ClearGoalTarget(GOALTARGET *);
void SetGoalTarget(GOALGOTO *pgoal, GOALTARGET *ptarget);
void SetSearchGoal(GOALSEARCH *, GOAL *);
}
#include "clock.h"
#include "goal.h"
extern "C" const float RO_FLT_002A5398;
extern "C" void SetSearchState(GOALSEARCH *goal, int newState)
{
    if (newState == goal->state)
        return;
    Goal_Pop(&goal->pgoalChild);
    goal->state = newState;
    goal->tState = g_2dded0.t;
    switch (newState) {
    case 0: {
        GOALANIM *idle = (GOALANIM *)PushStepGoal(GOAL_GUARD(goal), GOALCID_Anim);
        idle->sgs = 0xC;
        idle->Activate();
        break;
    }
    case 1: {
        GOALGOTO *go = (GOALGOTO *)PushStepGoal(GOAL_GUARD(goal), GOALCID_Goto);
        go->fLink = 1;
        QW pos = PosSearchGoal(goal);
        GOALTARGET target;
        ClearGoalTarget(&target);
        target.pos = pos;
        SetGoalTarget(go, &target);
        go->Activate();
        goal->field_0x38 = RO_FLT_002A5398;
        break;
    }
    case 2: {
        QW posGoal = PosSearchGoal(goal);
        QW pos = PosLoWorld(goal->pstep);
        QW offset = VectorSub(posGoal, pos);
        GUARDHEADING *pheading = &GOAL_GUARD(goal)->heading;
        float angle = atan2f(LaneYInGeneralRegister(offset), LaneX(offset));
        SetGuardHeadingRad(pheading, angle);
        GOAL *goal9E = PushStepGoal(GOAL_GUARD(goal), GOALCID_Anim9E);
        goal9E->Activate();
        ResetSearchTimers(goal);
        break;
    }
    case 3: {
        GOALGOTO *go = (GOALGOTO *)PushStepGoal(GOAL_GUARD(goal), GOALCID_Goto);
        go->fLink = 1;
        PickSearchPoints(goal);
        GotoNextSearchPoint(goal);
        go->Activate();
        break;
    }
    case 4: {
        GOALANIM *idle = (GOALANIM *)PushStepGoal(GOAL_GUARD(goal), GOALCID_Anim);
        idle->sgs = 0xE;
        idle->Activate();
        SetSearchGoal(goal, 0);
        goal->fChanged = 0;
        break;
    }
    case 5: {
        GOALANIM *goal9E = (GOALANIM *)PushStepGoal(GOAL_GUARD(goal), GOALCID_Anim9E);
        goal9E->sgs = 1;
        goal9E->Activate();
        break;
    }
    }
}
