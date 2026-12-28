// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "step.h"
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" {
void func_00174B28(struct GOALANIM *goal);

void func_00175090(GOALANIM *pgoal) {
    func_00174B28(pgoal);
    STEP *pstep = pgoal->pstep;
    SetXfKind(pstep, pstep->pxfLinear, 2);
    if (pgoal->ptarget == 0) {
        pstep = pgoal->pstep;
        SetXfKind(pstep, pstep->pxfAngular, 2);
    }
}

}
