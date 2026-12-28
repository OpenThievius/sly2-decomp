// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" {
int Goal_FHasActiveLinked(GOAL *);
int func_00209098(STEPGUARD *);
void GoalGotoTarget_SetState(GOALGOTOTARGET *, int);
struct LO;
s128 PosLoWorld(LO *plo);
struct LO;
QW ConvertAloPos(LO *from, LO *to, QW position);
void ClearGoalTarget(GOALTARGET *);
void SetGoalTarget(GOALGOTO *pgoal, GOALTARGET *ptarget);
}

extern "C" void GoalGotoTarget_Update(GOALGOTOTARGET *pgoal)
{
    Goal_Update(pgoal);
    QW posTarget = PosLoWorld(pgoal->ptarget);
    float distance = LaneX(SqrtX(SquaredLengthXy(VectorSub(posTarget, PosLoWorld(pgoal->pstep)))));
    while (!Goal_FHasActiveLinked(pgoal)) {
        int state = pgoal->state;
        switch (state) {
        case 0:
            if (func_00209098(GOAL_GUARD(pgoal))) {
                GoalGotoTarget_SetState(pgoal, 2);
            } else if (distance > 1000.0f) {
                GoalGotoTarget_SetState(pgoal, 1);
            } else if (LaneX(SqrtX(SquaredLengthXy(VectorSub(pgoal->pos, posTarget)))) > 250.0f) {
                pgoal->pos = posTarget;
                QW pos = ConvertAloPos(pgoal->ptarget, 0, pgoal->offset);
                GOALTARGET target;
                ClearGoalTarget(&target);
                target.pos = pos;
                SetGoalTarget((GOALGOTO *)pgoal->pgoalChild, &target);
            }
            break;
        case 1:
            if (func_00209098(GOAL_GUARD(pgoal))) {
                GoalGotoTarget_SetState(pgoal, 2);
            } else if (distance < 700.0f) {
                GoalGotoTarget_SetState(pgoal, 0);
            } else if (LaneX(SqrtX(SquaredLengthXy(VectorSub(pgoal->pos, posTarget)))) > 250.0f) {
                pgoal->pos = posTarget;
                GOALTARGET target;
                ClearGoalTarget(&target);
                target.pos = posTarget;
                SetGoalTarget((GOALGOTO *)pgoal->pgoalChild, &target);
            }
            break;
        case 2:
            if (!func_00209098(GOAL_GUARD(pgoal)))
                GoalGotoTarget_SetState(pgoal, 0);
            break;
        }
        if (state == pgoal->state)
            break;
    }
}
