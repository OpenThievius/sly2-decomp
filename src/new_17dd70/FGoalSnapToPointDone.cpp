#include "stepguard.h"
#include "goals.h"
extern "C" s32 FGoalAnimDone(struct GOALANIM *goal);

/* whether GoalSnapToPoint is done */
extern "C" int FGoalSnapToPointDone(GOALSNAPTOPOINT *pgoal) {
    if ((GOAL_GUARD(pgoal)->grf & 1) != 0) {
        if (FGoalAnimDone((GOALANIM *)pgoal->pgoalChild) == 0) {
            return 0;
        }
    }
    return FGoalTargetInRange(&pgoal->target, GOAL_GUARD(pgoal), 25.0f);
}
