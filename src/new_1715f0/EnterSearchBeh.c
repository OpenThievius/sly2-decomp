/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
struct GOAL;

struct GOAL;
void SetSearchState(struct GOALSEARCH *goal, s32 state);
void Goal_Activate(struct GOAL *pgoal);

void EnterSearchBeh(struct GOALSEARCH *goal) {
    Goal_Activate((struct GOAL *)goal);
    SetSearchState(goal, 0);
}
