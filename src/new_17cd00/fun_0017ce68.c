/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goalb9.h"
#include "sly2.h"
struct GOAL;

void AddGuardSgs(void *pguard, s32 sgs);
void Goal_Init(struct GOAL *pgoal);

void func_0017CE68(struct GOALB9 *pgoal) {
    Goal_Init((struct GOAL *)pgoal);
    pgoal->state = -1;
    AddGuardSgs(pgoal->pstep, 0x27);
}
