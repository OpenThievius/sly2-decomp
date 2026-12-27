// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
extern "C" {
void GoalHit_Deactivate(GOALHIT *pgoal);
void func_00179820(GOALHIT *pgoal) {
    GoalHit_Deactivate(pgoal);
    LO *plo = ((STEPGUARD *)pgoal->pstep)->field_0xFEC;
    if (plo != 0) {
        plo->Remove();
    }
}
}
