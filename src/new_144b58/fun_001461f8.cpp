#include "sly2.h"
#include "goals.h"
#include "jt.h"
extern "C" {
void func_001EEF70(GOAL *);
void func_00146650(struct GOALPARTNERATTACK *pgoal, s32 state);
void func_001461F8(GOALPARTNERATTACK *pgoal) {
    func_001EEF70(pgoal);
    func_00146650(pgoal, GOALPARTNERATTACKSTATE_Face);
    JT *pjt = GOAL_JT(pgoal);
    pjt->SetFocus(4, (STEPGUARD *)pgoal->ploTarget, 4, (STEPGUARD *)pgoal->ploTarget);
    GOAL_JT(pgoal)->fFocusBusy |= 1;
}
}
