#include "sly2.h"
#include "goal.h"
#include "goalpost.h"
extern "C" void func_001EEF68(GOALPOSTRUN *);
extern "C" void AddGuardSgs(STEPGUARD *, int);
extern "C" void func_00155560(GOALPOSTRUN *pgoal)
{
    func_001EEF68(pgoal);
    AddGuardSgs(GOAL_GUARD(pgoal), 0x22);
    pgoal->state = -1;
}
