#include "types.h"
#include "goals.h"
extern "C" void func_001EEF68();
extern float D_FLT_002BE624, D_FLT_002BE628, D_FLT_002BE62C;
extern "C" void GoalFollowCrv_Init(GOALFOLLOWCRV *goal)
{
    func_001EEF68();
    goal->s = goal->sHint = -1.0f;
    goal->result = 0;
    goal->field_0x64 = D_FLT_002BE62C;
    goal->nearDist = D_FLT_002BE624;
    goal->farDist = D_FLT_002BE628;
    goal->state = -1;
    goal->fSnap = 1;
}
