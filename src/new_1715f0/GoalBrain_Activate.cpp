// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
extern "C" {

void GoalBrain_SetCommand(GOALBRAIN *goal, GOALCMD *pcmd);
void Goal_Activate(GOAL *pgoal);

void GoalBrain_Activate(GOALBRAIN *goal) {
    GOALCMD cmd;

    Goal_Activate(goal);
    memset(&cmd, 0, sizeof(cmd));
    cmd.type = GOALCMDK_Start;
    GoalBrain_SetCommand(goal, &cmd);
}

}
