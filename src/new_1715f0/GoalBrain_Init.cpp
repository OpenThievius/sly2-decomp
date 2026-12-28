#include "types.h"
#include "goals.h"
extern "C" void Goal_Init(GOALBRAIN *);
extern "C" void GoalBrain_Init(GOALBRAIN *goal)
{
    Goal_Init(goal);
    goal->cmd.type = GOALCMDK_Nil;
}
