/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"

void func_0017B8B0(struct GOAL *pgoal, s32 state);
void Goal_Activate(struct GOAL *pgoal);

void func_0017B840(struct GOAL *pgoal) {
    Goal_Activate(pgoal);
    func_0017B8B0(pgoal, 0);
}
