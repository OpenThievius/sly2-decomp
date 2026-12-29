#include "types.h"
#include "goals.h"
extern "C" {
void GoalGotoPos_SetPos(GOALGOTOPOS *, QW);
void Goal_Activate(GOAL *pgoal);
GOAL *PushStepGoal(STEP *, int);
void GoalGotoPos_Activate(GOALGOTOPOS *pgoal) {
    Goal_Activate(pgoal);
    GOALFOLLOWCRVVJOY *pgoalFollow = (GOALFOLLOWCRVVJOY *)PushStepGoal(pgoal->pstep, GOALCID_FollowCrvVjoy);
    pgoalFollow->field_0x40 = pgoal->fSimple;
    pgoalFollow->field_0x64 = pgoal->field_0x34;
    pgoalFollow->field_0xCC = pgoal->field_0x38;
    pgoalFollow->field_0xD0 = pgoal->field_0x3C;
    GoalGotoPos_SetPos(pgoal, pgoal->posGoal);
    pgoalFollow->Activate();
}
}
