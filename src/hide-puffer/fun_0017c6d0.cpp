// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" {
void func_001EEF98(GOAL *);
int func_001EF0A8(GOAL *);
int func_00209098(STEPGUARD *);
void func_0017C928(GOALGOTOTARGET *, int);
struct LO;
s128 PosLoWorld(LO *plo);
struct LO;
QW ConvertAloPos(LO *from, LO *to, QW position);
void func_002562A8(GOALTARGET *);
void SetGoalTarget(GOAL *, GOALTARGET *);
}

extern "C" void func_0017C6D0(GOALGOTOTARGET *pgoal)
{
    func_001EEF98(pgoal);
    QW posTarget = PosLoWorld(pgoal->ptarget);
    float distance = LaneX(SqrtX(SquaredLengthXy(VectorSub(posTarget, PosLoWorld(pgoal->pstep)))));
    while (!func_001EF0A8(pgoal)) {
        int state = pgoal->state;
        switch (state) {
        case 0:
            if (func_00209098(GOAL_GUARD(pgoal))) {
                func_0017C928(pgoal, 2);
            } else if (distance > 1000.0f) {
                func_0017C928(pgoal, 1);
            } else if (LaneX(SqrtX(SquaredLengthXy(VectorSub(pgoal->pos, posTarget)))) > 250.0f) {
                pgoal->pos = posTarget;
                QW pos = ConvertAloPos(pgoal->ptarget, 0, pgoal->offset);
                GOALTARGET target;
                func_002562A8(&target);
                target.pos = pos;
                SetGoalTarget(pgoal->pgoalChild, &target);
            }
            break;
        case 1:
            if (func_00209098(GOAL_GUARD(pgoal))) {
                func_0017C928(pgoal, 2);
            } else if (distance < 700.0f) {
                func_0017C928(pgoal, 0);
            } else if (LaneX(SqrtX(SquaredLengthXy(VectorSub(pgoal->pos, posTarget)))) > 250.0f) {
                pgoal->pos = posTarget;
                GOALTARGET target;
                func_002562A8(&target);
                target.pos = posTarget;
                SetGoalTarget(pgoal->pgoalChild, &target);
            }
            break;
        case 2:
            if (!func_00209098(GOAL_GUARD(pgoal)))
                func_0017C928(pgoal, 0);
            break;
        }
        if (state == pgoal->state)
            break;
    }
}
