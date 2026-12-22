// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"

struct CHILD { char pad[0x30]; int state; };
struct GOAL { char pad[0x10]; void *guard; int gap; CHILD *child; char pad2[0x30 - 0x1C]; int state; char pad3[4]; void *target; };

extern "C" void func_001EEF98(GOAL *);
extern "C" int func_001EF0A8(GOAL *);
extern "C" void func_00155788(GOAL *, int);
extern "C" QW PosLoWorld(void *);

extern "C" void GoalPostRun_Update(GOAL *goal)
{
    func_001EEF98(goal);
    int previous;
    while (!func_001EF0A8(goal)) {
        previous = goal->state;
        if (previous == 0) {
            CHILD *child = goal->child;
            QW posGuard = PosLoWorld(goal->guard);
            QW posTarget = PosLoWorld(goal->target);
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
