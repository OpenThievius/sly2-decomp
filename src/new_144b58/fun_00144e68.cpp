#include "types.h"
#include "goals.h"
extern "C" {
void GoalGotoPos_SetPos(GOALGOTOPOS *, QW);
void func_001EEF70(GOAL *);
GOAL *func_00205438(STEP *, int);
void func_00144E68(GOALGOTOPOS *pgoal) {
    func_001EEF70(pgoal);
    GOALFOLLOWCRVVJOY *pgoalFollow = (GOALFOLLOWCRVVJOY *)func_00205438(pgoal->pstep, GOALCID_FollowCrvVjoy);
    pgoalFollow->field_0x40 = pgoal->fSimple;
    pgoalFollow->field_0x64 = pgoal->field_0x34;
    pgoalFollow->field_0xCC = pgoal->field_0x38;
    pgoalFollow->field_0xD0 = pgoal->field_0x3C;
    GoalGotoPos_SetPos(pgoal, pgoal->posGoal);
    pgoalFollow->Activate();
}
}
