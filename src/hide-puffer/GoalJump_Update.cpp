// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
extern "C" {
void GoalAnim_Update(GOALANIM *pgoal);
struct GUARDHEADING;
struct MATRIX3Q;
void SetGuardHeadingMat(struct GUARDHEADING *pheading, struct MATRIX3Q *pmat);

void GoalJump_Update(GOALJUMP *pgoal) {
    GoalAnim_Update(pgoal);
    if ((pgoal->fMatrix != 0) && (pgoal->state == 0) && (((JUMPER *)pgoal->panimref->pinst)->state >= 2)) {
        SetGuardHeadingMat(&((STEPGUARD *)pgoal->pstep)->heading, &pgoal->mat);
    }
}

}
