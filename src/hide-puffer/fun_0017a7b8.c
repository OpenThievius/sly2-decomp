/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"

struct GOALB0;

void Goal_Deactivate(struct GOAL *pgoal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);
void func_0017A8C8(struct GOALB0 *pgoal, int state);

void func_0017A7B8(struct GOAL *pgoal) {
    Goal_Deactivate(pgoal);
    func_0017A8C8((struct GOALB0 *)pgoal, -1);
    RemoveGuardSgs(pgoal->pstep, 0x16);
}
