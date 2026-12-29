/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goalpatrol.h"
#include "guardview.h"
struct GOALPATROL;
struct STEPGUARD;
struct GOAL;

struct SNDSYSTEM;

void Goal_Deactivate(struct GOAL *goal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);
void GoalPatrol_SetState(struct GOALPATROL *pgoal, int stateNew);
void func_001FEEA0(struct SNDSYSTEM *self);
extern struct SNDSYSTEM g_sndsystem;

void GoalPatrol_Deactivate(struct GOALPATROL *pgoal) {
    Goal_Deactivate((struct GOAL *)pgoal);
    GoalPatrol_SetState(pgoal, GOALPATROLSTATE_Nil);
    RemoveGuardSgs(pgoal->pstep, 0x24);
    func_001FEEA0(&g_sndsystem);
    ((struct STEPGUARDVIEW *)pgoal->pstep)->field_0x4A4 = 1;
}
