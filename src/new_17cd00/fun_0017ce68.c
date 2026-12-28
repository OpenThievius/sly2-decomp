/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goalb9.h"
#include "sly2.h"

void AddGuardSgs(void *pguard, s32 sgs);
void Goal_Init(struct GOALB9 *pgoal);

void func_0017CE68(struct GOALB9 *pgoal) {
    Goal_Init(pgoal);
    pgoal->state = -1;
    AddGuardSgs(pgoal->pstep, 0x27);
}
