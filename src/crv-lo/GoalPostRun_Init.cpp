#include "sly2.h"
#include "goal.h"
#include "goalpost.h"
extern "C" void Goal_Init(GOAL *pgoal);
extern "C" void AddGuardSgs(STEPGUARD *, int);
extern "C" void GoalPostRun_Init(GOALPOSTRUN *pgoal)
{
    Goal_Init(pgoal);
    AddGuardSgs(GOAL_GUARD(pgoal), 0x22);
    pgoal->state = -1;
}
