#include "types.h"
#include "goals.h"
extern "C" void Goal_Init(GOALANIM *);
extern "C" void GoalAnim_Init(GOALANIM *goal)
{
    Goal_Init(goal);
    goal->sgs = 0;
    goal->state = -1;
}
