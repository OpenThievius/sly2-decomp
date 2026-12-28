/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"

void SetSearchState(struct GOALSEARCH *goal, s32 state);
void Goal_Activate(void);

void func_00171FA0(struct GOALSEARCH *goal) {
    Goal_Activate();
    SetSearchState(goal, 0);
}
