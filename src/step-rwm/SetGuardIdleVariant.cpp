// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
extern "C" GOAL *GoalStack_PgoalFind(GOALSTACK *stack, int cid);
extern "C" void GoalBrain_SetCommand(GOALBRAIN *, GOALCMD *);

extern "C" void SetGuardIdleVariant(STEPGUARD *pguard, int variant)
{
    if (pguard->field_0x2E8 == variant)
        return;
    pguard->field_0x2E8 = variant;
    memset(pguard->scratch, 0, 0xC);
    GOALBRAIN *pgoal = (GOALBRAIN *)GoalStack_PgoalFind(pguard->pgoalstack(), GOALCID_Brain);
    if (pgoal != 0) {
        int kind = pgoal->cmd.type;
        if (kind == GOALCMDK_Idle) {
            GOALCMD cmd;
            memset(&cmd, 0, sizeof(cmd));
            cmd.type = GOALCMDK_Nil;
            GoalBrain_SetCommand(pgoal, &cmd);
            memset(pguard->scratch, 0, 0xC);
            cmd.type = kind;
            GoalBrain_SetCommand(pgoal, &cmd);
        }
    }
}
