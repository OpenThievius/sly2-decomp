#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
extern "C" int GoalFollowRoute_FAtWaypoint(GOALFOLLOWROUTE *pgoal)
{
    return FGoalTargetInRange(&pgoal->proute->awaypoint[pgoal->index], GOAL_GUARD(pgoal), 25.0f);
}
