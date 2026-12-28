/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"

void AddGuardSgs(void *pguard, s32 sgs);
void Goal_Init(struct GOAL *pgoal);

void func_0017D2B0(struct GOAL *pgoal) {
    Goal_Init(pgoal);
    AddGuardSgs(pgoal->pstep, 0x29);
}
