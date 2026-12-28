/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"

struct GOALB3;

void Goal_Deactivate(struct GOAL *pgoal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);
void func_0017C550(struct GOALB3 *pgoal, int state);

void func_0017BFB8(struct GOAL *pgoal) {
    Goal_Deactivate(pgoal);
    func_0017C550((struct GOALB3 *)pgoal, -1);
    RemoveGuardSgs(pgoal->pstep, 0x19);
}
