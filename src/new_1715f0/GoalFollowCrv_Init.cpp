#include "types.h"
#include "goals.h"
extern "C" void Goal_Init(GOAL *pgoal);
extern float D_FLT_002BE624, D_FLT_002BE628, D_FLT_002BE62C;
extern "C" void GoalFollowCrv_Init(GOALFOLLOWCRV *goal)
{
    Goal_Init(goal);
    goal->s = goal->sHint = -1.0f;
    goal->result = 0;
    goal->field_0x64 = D_FLT_002BE62C;
    goal->nearDist = D_FLT_002BE624;
    goal->farDist = D_FLT_002BE628;
    goal->state = -1;
    goal->fSnap = 1;
}
