// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
extern "C" {
s32 FIsGuardInSgs(STEPGUARD *, s32);
void GoalStun_SetState(GOAL *, s32);
GOAL *FindStepGoal(STEPGUARD *, s32);
void NotifyGuardThrown(STEPGUARD *pguard) {
    if ((FIsGuardInSgs(pguard, 0x16) != 0) || (FIsGuardInSgs(pguard, 0x13) != 0)) {
        GoalStun_SetState(FindStepGoal(pguard, GOALCID_B0), 3);
    }
}
}
