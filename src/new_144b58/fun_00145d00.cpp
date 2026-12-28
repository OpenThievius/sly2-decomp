#include "sly2.h"
#include "goals.h"
#include "jt.h"
extern "C" {
void Goal_Activate(GOAL *pgoal);
void func_00146158(struct GOALPARTNERATTACK *pgoal, s32 state);
void func_00145D00(GOALPARTNERATTACK *pgoal) {
    Goal_Activate(pgoal);
    func_00146158(pgoal, GOALPARTNERATTACKSTATE_Face);
    JT *pjt = GOAL_JT(pgoal);
    pjt->SetFocus(4, (STEPGUARD *)pgoal->ploTarget, 4, (STEPGUARD *)pgoal->ploTarget);
    GOAL_JT(pgoal)->fFocusBusy |= 1;
}
}
