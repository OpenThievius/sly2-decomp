// SPDX-License-Identifier: GPL-3.0-or-later
#include "goal.h"
#include "goalstack.h"
#include "sly2.h"
struct OBJ;
extern "C" int CbGoalMax();
extern "C" void *PgoalConstruct(int, OBJ *, void *);
extern "C" GOAL *GoalStack_Push(GOALSTACK *stack, int cid)
{
    GOAL *parent;
    if (stack->count == 0)
        parent = 0;
    else
        parent = stack->apgoal[stack->count - 1];
    GOAL *buffer = stack->apgoal[stack->count];
    stack->count++;
    memset(buffer, 0, CbGoalMax());
    GOAL *goal = (GOAL *)PgoalConstruct(cid, (OBJ *)buffer, buffer);
    goal->plink = parent;
    goal->pstep = stack->pstep;
    if (parent)
        parent->pgoalChild = goal;
    goal->Init();
    return goal;
}
