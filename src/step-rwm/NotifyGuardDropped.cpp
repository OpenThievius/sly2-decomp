// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
#include "util_splice_bif_api.h"
extern "C" int FIsGuardInSgs(STEPGUARD *, int);
extern "C" GOAL *FindStepGoal(STEPGUARD *, int);
extern "C" void GoalStun_SetState(GOALB0 *, int);
extern "C" void GoalAnimLeap_SetState(GOALGRAB *, int);
extern "C" float D_002C3DA8;
extern "C" void NotifyGuardDropped(STEPGUARD *guard)
{
    if (FIsGuardInSgs(guard, 0x12) || FIsGuardInSgs(guard, 0x13)) {
        GoalStun_SetState((GOALB0 *)FindStepGoal(guard, GOALCID_B0), 2);
    } else if (FIsGuardInSgs(guard, 0x17)) {
        GOALGRAB *goal = (GOALGRAB *)FindStepGoal(guard, GOALCID_Grab);
        int phase = goal->phase;
        if (phase != 3 && phase != 6) GoalAnimLeap_SetState(goal, 2);
    } else {
        return;
    }
    QW velocity = guard->GetVelocityVec();
    QW limited = ClampVectorLength(velocity, D_002C3DA8);
    guard->Slot35(limited);
}
