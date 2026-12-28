#include "sly2.h"
#include "goals.h"
#include "jt.h"
extern "C" {
void Goal_Activate(GOAL *pgoal);
void GoalPartnerAttack_SetState(GOALPARTNERATTACK *, int);
void GoalPartnerAttackSly_Activate(GOALPARTNERATTACK *pgoal) {
    Goal_Activate(pgoal);
    GoalPartnerAttack_SetState(pgoal, GOALPARTNERATTACKSTATE_Face);
    JT *pjt = GOAL_JT(pgoal);
    pjt->SetFocus(4, (STEPGUARD *)pgoal->ploTarget, 4, (STEPGUARD *)pgoal->ploTarget);
    GOAL_JT(pgoal)->fFocusBusy |= 1;
}
}
