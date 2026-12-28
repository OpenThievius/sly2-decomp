// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "goals.h"
#include "step.h"
extern "C" void GoalStack_Clear(GOALSTACK *);
extern "C" struct GOAL *PushStepGoal(struct STEP *pstep, s32 type);
extern "C" void SetStepPartnerFollow(STEP *self, int ploLeader, QW offset)
{
    GoalStack_Clear(self->pgoalstack());
    if (ploLeader != 0) {
        GOALPARTNERFOLLOW *pgoal = (GOALPARTNERFOLLOW *)PushStepGoal(self, GOALCID_PartnerFollow);
        pgoal->ploLeader = (LO *)ploLeader;
        pgoal->offset = offset;
        pgoal->Activate();
    }
}
