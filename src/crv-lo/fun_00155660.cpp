// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "goalpost.h"

extern "C" void func_001EEF98(GOALPOSTRUN *);
extern "C" int func_001EF0A8(GOALPOSTRUN *);
extern "C" void func_00155788(GOALPOSTRUN *, int);
extern "C" QW PosLoWorld(void *);

extern "C" void GoalPostRun_Update(GOALPOSTRUN *goal)
{
    func_001EEF98(goal);
    int previous;
    while (!func_001EF0A8(goal)) {
        previous = goal->state;
        if (previous == 0) {
            GOALB3 *child = (GOALB3 *)goal->pgoalChild;
            QW posGuard = PosLoWorld(goal->pstep);
            QW posTarget = PosLoWorld(goal->ptarget);
            QW delta = VectorSub(posGuard, posTarget);
            float length = LaneX(SqrtX(DotProductXy(delta, delta)));
            int result = 0;
            if (length < 850.0f) {
                float z = LaneZInGeneralRegister(delta);
                if (__builtin_fabsf(z) < 400.0f) {
                    if (child->state)
                        result = 1;
                }
            }
            if (result)
                func_00155788(goal, 1);
        }
        if (goal->state == previous)
            return;
    }
}
