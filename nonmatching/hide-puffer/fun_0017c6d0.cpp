/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "stepguard.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" {
void func_001EEF98(GOAL *);
int func_001EF0A8(GOAL *);
int func_00209098(STEPGUARD *);
void func_0017C928(GOALGOTOTARGET *, int);
QW PosLoWorld(LO *);
QW ConvertAloPos(void *, void *, QW);
void func_002562A8(GOALTARGET *);
void SetGoalTarget(GOALGOTO *, GOALTARGET *);
}
extern "C" void func_0017C6D0(GOALGOTOTARGET *goal)
{
    func_001EEF98(goal);
    QW target = PosLoWorld(goal->ptarget);
    QW actor = PosLoWorld(goal->pstep);
    float distance = LaneX(SqrtX(SquaredLengthXy(VectorSub(target, actor))));
    while (!func_001EF0A8(goal)) {
        int state = goal->state;
        if (state == 0) {
            if (func_00209098((STEPGUARD *)goal->pstep)) {
                func_0017C928(goal, 2);
            } else if (distance > 1000.0f) {
                func_0017C928(goal, 1);
            } else {
                float drift = LaneX(SqrtX(SquaredLengthXy(VectorSub(goal->pos, target))));
                if (drift > 250.0f) {
                    goal->pos = ConvertAloPos(goal->ptarget, 0, goal->offset);
                    GOALTARGET dest;
                    func_002562A8(&dest);
                    dest.pos = target;
                    SetGoalTarget((GOALGOTO *)goal->pgoalChild, &dest);
                }
            }
        } else if (state == 1) {
            if (func_00209098((STEPGUARD *)goal->pstep)) {
                func_0017C928(goal, 2);
            } else if (distance < 700.0f) {
                func_0017C928(goal, 0);
            } else {
                float drift = LaneX(SqrtX(SquaredLengthXy(VectorSub(goal->pos, target))));
                if (drift > 250.0f) {
                    goal->pos = target;
                    GOALTARGET dest;
                    func_002562A8(&dest);
                    dest.pos = target;
                    SetGoalTarget((GOALGOTO *)goal->pgoalChild, &dest);
                }
            }
        } else if (state == 2) {
            if (!func_00209098((STEPGUARD *)goal->pstep))
                func_0017C928(goal, 0);
        }
        if (state == goal->state)
            break;
    }
}
