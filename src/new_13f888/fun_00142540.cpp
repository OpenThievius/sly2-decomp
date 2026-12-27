// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "goals.h"
#include "step.h"
extern "C" void GoalStack_Clear(GOALSTACK *);
extern "C" GOAL *func_00205438(STEP *, int);
extern "C" void func_00142540(STEP *self, int ploLeader, QW offset)
{
    GoalStack_Clear(self->pgoalstack());
    if (ploLeader != 0) {
        GOALPARTNERFOLLOW *pgoal = (GOALPARTNERFOLLOW *)func_00205438(self, GOALCID_PartnerFollow);
        pgoal->ploLeader = (LO *)ploLeader;
        pgoal->offset = offset;
        pgoal->Activate();
    }
}
