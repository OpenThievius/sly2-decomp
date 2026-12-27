#include "goals.h"
extern "C" {
int GoalFollowCrv_FAtEnd(GOALFOLLOWCRV *);
int GoalGotoPos_FArrived(GOAL *pgoal) {
    int fArrived = 0;
    GOALFOLLOWCRV *pgoalFollow = (GOALFOLLOWCRV *)pgoal->pgoalChild;
    if (GoalFollowCrv_FAtEnd(pgoalFollow) || pgoalFollow->state == 2)
        fArrived = 1;
    return fArrived;
}
}
