/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"

void Goal_Deactivate(struct GOAL *goal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);
void func_0017E6B0(struct GOALFOLLOWROUTE *pgoal, int newState);
void func_001EF038(struct GOAL *goal);

void func_0017E410(struct GOALFOLLOWROUTE *pgoal) {
    Goal_Deactivate((struct GOAL *)pgoal);
    func_0017E6B0(pgoal, -1);
    func_001EF038((struct GOAL *)pgoal);
    RemoveGuardSgs(pgoal->pstep, 0x2C);
}
