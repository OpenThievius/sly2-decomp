/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"

void GoalAnim_Deactivate(struct GOAL *pgoal);
void Goal_MarkInactive(struct GOAL *pgoal);

void func_0017A3D0(struct GOAL *pgoal) {
    GoalAnim_Deactivate(pgoal);
    Goal_MarkInactive(pgoal);
}
