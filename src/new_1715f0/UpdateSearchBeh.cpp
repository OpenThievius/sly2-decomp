// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "clock.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "stepguard.h"
#include "goals.h"
extern "C" {
s32 Goal_FHasActiveLinked(GOAL *goal);
s32 FGoalAnimDone(struct GOALANIM *goal);
int func_00209098(STEPGUARD *pguard);
struct GUARDHEADING;
void SetGuardHeadingRad(struct GUARDHEADING *pheading, f32 radTarget);
int FSearchGoalNear(GOAL *pgoal);
QW PosSearchGoal(GOALSEARCH *);
void ResetSearchTimers(GOALSEARCH *);
void GotoNextSearchPoint(GOALSEARCH *);
void ClearGoalTarget(GOALTARGET *ptarget);
void SetGoalTarget(GOALGOTO *pgoal, GOALTARGET *ptarget);
s32 GoalGoto_FArrived(struct GOALGOTO *pgoal);
s32 GoalGoto_FBlocked(GOALGOTO *pgoal);
void SetSearchState(GOALSEARCH *, int);
struct LO;
s128 PosLoWorld(LO *plo);
float atan2f(float, float);
}

extern "C" void UpdateSearchBeh(GOALSEARCH *search)
{
    Goal_Update(search);
    while (!Goal_FHasActiveLinked(search)) {
        int state = search->state;
        switch (state) {
        case 0:
            if (FGoalAnimDone((struct GOALANIM *)search->pgoalChild))
                SetSearchState(search, 1);
            break;
        case 1:
            if (func_00209098((STEPGUARD *)search->pstep)) {
                SetSearchState(search, 5);
            } else if (search->fChanged) {
                if (FSearchGoalNear(search)) {
                    SetSearchState(search, 2);
                } else {
                    QW pos = PosSearchGoal(search);
                    GOALTARGET target;
                    ClearGoalTarget(&target);
                    target.pos = pos;
                    SetGoalTarget((GOALGOTO *)search->pgoalChild, &target);
                }
                search->fChanged = 0;
            } else if (FSearchGoalNear(search) || GoalGoto_FArrived((struct GOALGOTO *)search->pgoalChild) || GoalGoto_FBlocked((GOALGOTO *)search->pgoalChild)) {
                SetSearchState(search, 2);
            }
            break;
        case 2:
            if (func_00209098((STEPGUARD *)search->pstep)) {
                SetSearchState(search, 5);
            } else if (search->fChanged) {
                if (FSearchGoalNear(search))
                    ResetSearchTimers(search);
                else
                    SetSearchState(search, 1);
                search->fChanged = 0;
            } else if (search->field_0x38 < g_2dded0.t || FGoalAnimDone((struct GOALANIM *)search->pgoalChild)) {
                SetSearchState(search, 4);
            } else if (search->field_0x3C < g_2dded0.t) {
                SetSearchState(search, 3);
            } else {
                QW offset = VectorSub(PosSearchGoal(search), PosLoWorld(search->pstep));
                void *pheading = &((STEPGUARD *)search->pstep)->heading;
                SetGuardHeadingRad((struct GUARDHEADING *)pheading, atan2f(LaneYInGeneralRegister(offset), LaneX(offset)));
            }
            break;
        case 3:
            if (func_00209098((STEPGUARD *)search->pstep)) {
                SetSearchState(search, 5);
            } else if (search->fChanged) {
                if (FSearchGoalNear(search))
                    SetSearchState(search, 2);
                else
                    SetSearchState(search, 1);
                search->fChanged = 0;
            } else if (search->field_0x38 < g_2dded0.t) {
                SetSearchState(search, 4);
            } else {
                GotoNextSearchPoint(search);
            }
            break;
        case 5:
            if (!func_00209098((STEPGUARD *)search->pstep))
                SetSearchState(search, 1);
            break;
        case 4:
            if (search->fChanged) {
                if (FSearchGoalNear(search))
                    SetSearchState(search, 2);
                else
                    SetSearchState(search, 1);
                search->fChanged = 0;
            } else if (FGoalAnimDone((struct GOALANIM *)search->pgoalChild)) {
                SetSearchState(search, -1);
            }
            break;
        }
        if (search->state == state)
            break;
    }
}
