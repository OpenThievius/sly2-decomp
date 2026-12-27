#include "stepguard.h"
#include "goals.h"
extern "C" int FGoalAnimDone(void *);
extern "C" int func_001C1FA0(void *, float, void *);

/* GoalSnapToPoint's done function */
int func_0017EAE8(GOALSNAPTOPOINT *pgoal) {
    if ((GOAL_GUARD(pgoal)->grf & 1) != 0) {
        if (FGoalAnimDone(pgoal->pgoalChild) == 0) {
            return 0;
        }
    }
    return func_001C1FA0(&pgoal->target, 25.0f, GOAL_GUARD(pgoal));
}
