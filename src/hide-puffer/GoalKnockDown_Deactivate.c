/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"

struct GOALHIT;

void GoalHit_Deactivate(struct GOALHIT *pgoal);
void RecalcSwOxfFilterForObject(void *pworld, void *pobject);
extern u8 g_sw[];

void GoalKnockDown_Deactivate(struct GOAL *pgoal) {
    GoalHit_Deactivate((struct GOALHIT *)pgoal);
    RecalcSwOxfFilterForObject(g_sw, pgoal->pstep);
}
