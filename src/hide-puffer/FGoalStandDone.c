/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"

s32 FGoalStandDone(struct GOALSTAND *pgoal) {
    return ~pgoal->state == 0;
}
