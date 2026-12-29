/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"

s32 FGoalFollowRouteDone(struct GOALFOLLOWROUTE *pgoal) {
    return pgoal->state == GOALPARTNERATTACKSTATE_Nil;
}
