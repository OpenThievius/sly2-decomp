/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "guardview.h"

struct GOAL *GoalStack_Push(struct GOALSTACK *stack, int goalk);

struct GOAL *PushStepGoal(struct STEPVIEW *pstep, s32 type) {
    return GoalStack_Push(&pstep->goalstack, type);
}
