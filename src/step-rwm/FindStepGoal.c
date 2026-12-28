/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "guardview.h"

struct GOAL *GoalStack_PgoalFind(struct GOALSTACK *stack, int cid);

struct GOAL *FindStepGoal(struct STEPGUARDVIEW *pguard, s32 type) {
    return GoalStack_PgoalFind(&pguard->goalstack, type);
}
