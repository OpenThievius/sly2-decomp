// SPDX-License-Identifier: GPL-3.0-or-later
#include "clock.h"
#include "goalpatrol.h"
extern "C" {
void GoalPatrol_SetState(GOALPATROL *, s32);
void Goal_Activate(GOAL *pgoal);
void GoalPatrol_Activate(GOALPATROL *pgoal) {
    Goal_Activate(pgoal);
    GoalPatrol_SetState(pgoal, GOALPATROLSTATE_Watch);
    pgoal->tActivate = g_2dded0.t;
    GOAL_GUARD(pgoal)->field_0x4A4 = 0;
}
}
