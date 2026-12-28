/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"

s32 FGoalFleeDone(struct GOALFLEE *pgoal) {
    return pgoal->state == GOALPARTNERATTACKSTATE_Nil;
}
