#include "types.h"
#include "goals.h"
extern "C" void func_001EEF68(GOALBRAIN *);
extern "C" void GoalBrain_Init(GOALBRAIN *goal)
{
    func_001EEF68(goal);
    goal->cmd.type = GOALCMDK_Nil;
}
