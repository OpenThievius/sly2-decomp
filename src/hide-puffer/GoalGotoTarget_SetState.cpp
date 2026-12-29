// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
#include "clock.h"
#include "goal.h"
extern "C" {
struct GOAL *PushStepGoal(STEP *pstep, s32 type);
struct LO;
s128 PosLoWorld(LO *plo);
struct LO;
QW ConvertAloPos(LO *from, LO *to, QW position);
void ClearGoalTarget(GOALTARGET *);
void SetGoalTarget(GOALGOTO *pgoal, GOALTARGET *ptarget);
}
extern "C" void GoalGotoTarget_SetState(GOALGOTOTARGET *pgoal, int state)
{
    if (state == pgoal->state)
        return;
    Goal_Pop(&pgoal->pgoalChild);
    pgoal->state = state;
    pgoal->tState = g_2dded0.t;
    switch (state) {
    case 1: {
        GOALGOTO *pgoto = (GOALGOTO *)PushStepGoal(pgoal->pstep, GOALCID_Goto);
        QW pos = PosLoWorld(pgoal->ptarget);
        pgoal->pos = pos;
        pgoto->fLink = 1;
        pgoto->ptarget = pgoal->ptarget;
        pgoto->field_0xAC = 1;
        GOALTARGET target;
        ClearGoalTarget(&target);
        target.pos = pos;
        SetGoalTarget(pgoto, &target);
        pgoto->field_0x38 = 0x1C;
        pgoto->Activate();
        break;
    }
    case 2: {
        GOALANIM *palert = (GOALANIM *)PushStepGoal(pgoal->pstep, GOALCID_Anim9E);
        LO *ptarget = pgoal->ptarget;
        palert->sgs = 1;
        palert->ptarget = ptarget;
        palert->Activate();
        break;
    }
    case 0: {
        GOALGOTO *pgoto = (GOALGOTO *)PushStepGoal(pgoal->pstep, GOALCID_Goto);
        pgoal->pos = PosLoWorld(pgoal->ptarget);
        QW offset = ConvertAloPos(pgoal->ptarget, 0, pgoal->offset);
        pgoto->fLink = 1;
        GOALTARGET target;
        ClearGoalTarget(&target);
        target.pos = offset;
        SetGoalTarget(pgoto, &target);
        pgoto->ptarget = pgoal->ptarget;
        pgoto->Activate();
        break;
    }
    }
}
