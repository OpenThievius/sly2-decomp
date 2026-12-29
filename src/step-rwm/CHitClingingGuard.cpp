// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
extern "C" {
s32 FIsGuardInSgs(STEPGUARD *, s32);
GOAL *FindStepGoal(STEPGUARD *, s32);

s32 CHitClingingGuard(STEPGUARD *pguard) {
    if (FIsGuardInSgs(pguard, 0x17) != 0) {
        return ((GOALGRAB *)FindStepGoal(pguard, GOALCID_Grab))->chit;
    }
    return 0;
}
}
