// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "step.h"
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" {
void GoalAnim_Deactivate(struct GOALANIM *goal);

void GoalAnim9E_Deactivate(GOALANIM *pgoal) {
    GoalAnim_Deactivate(pgoal);
    STEP *pstep = pgoal->pstep;
    SetXfKind(pstep, pstep->pxfLinear, 2);
    if (pgoal->ptarget == 0) {
        pstep = pgoal->pstep;
        SetXfKind(pstep, pstep->pxfAngular, 2);
    }
}

}
