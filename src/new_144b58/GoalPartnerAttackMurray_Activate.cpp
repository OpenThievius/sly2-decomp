#include "sly2.h"
#include "goals.h"
#include "jt.h"
extern "C" {
void Goal_Activate(GOAL *pgoal);
void GoalPartnerAttackMurray_SetState(struct GOALPARTNERATTACK *pgoal, s32 state);
void GoalPartnerAttackMurray_Activate(GOALPARTNERATTACK *pgoal) {
    Goal_Activate(pgoal);
    GoalPartnerAttackMurray_SetState(pgoal, GOALPARTNERATTACKSTATE_Face);
    JT *pjt = GOAL_JT(pgoal);
    pjt->SetFocus(4, (STEPGUARD *)pgoal->ploTarget, 4, (STEPGUARD *)pgoal->ploTarget);
    GOAL_JT(pgoal)->fFocusBusy |= 1;
}
}
