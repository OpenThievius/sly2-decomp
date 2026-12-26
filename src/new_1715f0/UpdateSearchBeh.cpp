// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "clock.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "stepguard.h"
#include "goals.h"
extern "C" {
void func_001EEF98(GOALSEARCH *);
int func_001EF0A8(GOALSEARCH *);
int FGoalAnimDone(GOAL *);
int func_00209098(STEP *);
void func_00209818(void *, float);
int func_00172658(GOALSEARCH *);
QW func_00172760(GOALSEARCH *);
void func_00172560(GOALSEARCH *);
void func_00172F10(GOALSEARCH *);
void func_002562A8(GOALTARGET *);
void SetGoalTarget(GOAL *, GOALTARGET *);
int GoalGoto_FArrived(GOAL *);
int GoalGoto_FBlocked(GOAL *);
void SetSearchState(GOALSEARCH *, int);
QW PosLoWorld(STEP *);
float atan2f(float, float);
}

extern "C" void UpdateSearchBeh(GOALSEARCH *pbeh)
{
    func_001EEF98(pbeh);
    while (!func_001EF0A8(pbeh)) {
        int state = pbeh->state;
        switch (state) {
        case 0:
            if (FGoalAnimDone(pbeh->pgoalChild))
                SetSearchState(pbeh, 1);
            break;
        case 1:
            if (func_00209098(pbeh->pstep)) {
                SetSearchState(pbeh, 5);
            } else if (pbeh->fChanged) {
                if (func_00172658(pbeh)) {
                    SetSearchState(pbeh, 2);
                } else {
                    QW target = func_00172760(pbeh);
                    GOALTARGET goal;
                    func_002562A8(&goal);
                    goal.pos = target;
                    SetGoalTarget(pbeh->pgoalChild, &goal);
                }
                pbeh->fChanged = 0;
            } else if (func_00172658(pbeh) || GoalGoto_FArrived(pbeh->pgoalChild) || GoalGoto_FBlocked(pbeh->pgoalChild)) {
                SetSearchState(pbeh, 2);
            }
            break;
        case 2:
            if (func_00209098(pbeh->pstep)) {
                SetSearchState(pbeh, 5);
            } else if (pbeh->fChanged) {
                if (func_00172658(pbeh))
                    func_00172560(pbeh);
                else
                    SetSearchState(pbeh, 1);
                pbeh->fChanged = 0;
            } else if (pbeh->field_0x38 < g_2dded0.t || FGoalAnimDone(pbeh->pgoalChild)) {
                SetSearchState(pbeh, 4);
            } else if (pbeh->field_0x3C < g_2dded0.t) {
                SetSearchState(pbeh, 3);
            } else {
                QW offset = VectorSub(func_00172760(pbeh), PosLoWorld(pbeh->pstep));
                void *pxps = &((STEPGUARD *)pbeh->pstep)->heading;
                func_00209818(pxps, atan2f(LaneYInGeneralRegister(offset), LaneX(offset)));
            }
            break;
        case 3:
            if (func_00209098(pbeh->pstep)) {
                SetSearchState(pbeh, 5);
            } else if (pbeh->fChanged) {
                if (func_00172658(pbeh))
                    SetSearchState(pbeh, 2);
                else
                    SetSearchState(pbeh, 1);
                pbeh->fChanged = 0;
            } else if (pbeh->field_0x38 < g_2dded0.t) {
                SetSearchState(pbeh, 4);
            } else {
                func_00172F10(pbeh);
            }
            break;
        case 5:
            if (!func_00209098(pbeh->pstep))
                SetSearchState(pbeh, 1);
            break;
        case 4:
            if (pbeh->fChanged) {
                if (func_00172658(pbeh))
                    SetSearchState(pbeh, 2);
                else
                    SetSearchState(pbeh, 1);
                pbeh->fChanged = 0;
            } else if (FGoalAnimDone(pbeh->pgoalChild)) {
                SetSearchState(pbeh, -1);
            }
            break;
        }
        if (pbeh->state == state)
            break;
    }
}
