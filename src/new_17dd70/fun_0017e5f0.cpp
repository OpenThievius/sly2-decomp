#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
extern "C" int func_001C1FA0(void *, STEPGUARD *, float);
int func_0017E5F0(GOALFOLLOWROUTE *pgoal)
{
    return func_001C1FA0(&pgoal->proute->awaypoint[pgoal->index], GOAL_GUARD(pgoal), 25.0f);
}
