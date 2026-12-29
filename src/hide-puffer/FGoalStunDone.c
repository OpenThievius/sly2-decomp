/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"

s32 FGoalStunDone(struct GOALB0 *pgoal) {
    return ~pgoal->state == 0;
}
