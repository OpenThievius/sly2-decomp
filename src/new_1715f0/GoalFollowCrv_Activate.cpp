#include "sly2.h"
#include "goals.h"
extern "C" float D_FLT_002BE62C;
extern "C" float D_FLT_002BE624;
extern "C" float D_FLT_002BE628;
extern "C" void Goal_Activate(GOAL *pgoal);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" void GoalFollowCrv_Activate(GOALFOLLOWCRV* goal)
{
    Goal_Activate(goal);
    goal->posGoal = PosLoWorld((LO *)goal->pstep);
    float radius = goal->field_0x64;
    radius = (radius > D_FLT_002BE62C) ? radius : D_FLT_002BE62C;
    float quarter = radius * 0.25f;
    goal->field_0x64 = radius;
    goal->nearDist = (quarter < D_FLT_002BE624) ? quarter : D_FLT_002BE624;
    goal->farDist = (radius < D_FLT_002BE628) ? radius : D_FLT_002BE628;
    goal->SetState(0);
}
