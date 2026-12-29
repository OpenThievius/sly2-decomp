// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
extern "C" {
void AddGuardSgs(STEPGUARD *pguard, int sgs);
void Goal_Init(GOAL *pgoal);

void GoalCrvRun_Init(GOALB8 *pgoal) {
    Goal_Init(pgoal);
    pgoal->state = -1;
    pgoal->field_0x38 = 1.0f;
    AddGuardSgs((STEPGUARD *)pgoal->pstep, 0x1B);
}

}
