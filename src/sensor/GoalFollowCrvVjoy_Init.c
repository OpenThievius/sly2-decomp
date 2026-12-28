/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"

struct GOALFOLLOWCRV;
void GoalFollowCrv_Init(struct GOALFOLLOWCRV *goal);

void GoalFollowCrvVjoy_Init(struct GOALFOLLOWCRVVJOY *pgoal) {
    GoalFollowCrv_Init(pgoal);
    pgoal->field_0xD0 = 1.0f;
}
