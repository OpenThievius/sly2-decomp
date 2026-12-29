#include "sly2.h"
#include "goals.h"
extern "C" struct GOAL *PushStepGoal(struct STEP *pstep, s32 type);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" void GoalFollowRoute_JumpToWaypoint(GOALFOLLOWROUTE *pgoal)
{
    GOALJUMP *pjump = (GOALJUMP *)PushStepGoal(pgoal->pstep, GOALCID_Jump);
    pjump->fTrackTarget = 1;
    GOALTARGET *pwaypoint = &pgoal->proute->awaypoint[pgoal->index];
    pjump->posTarget = PosGoalTarget(pwaypoint, PosLoWorld((LO *)pgoal->pstep));
    pjump->Activate();
}
