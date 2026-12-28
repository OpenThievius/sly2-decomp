/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"

struct GOALB8;

void Goal_Deactivate(struct GOAL *pgoal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);
void func_0017CD00(struct GOALB8 *pgoal, int state);

void func_0017CB40(struct GOAL *pgoal) {
    Goal_Deactivate(pgoal);
    func_0017CD00((struct GOALB8 *)pgoal, -1);
    RemoveGuardSgs(pgoal->pstep, 0x1B);
}
