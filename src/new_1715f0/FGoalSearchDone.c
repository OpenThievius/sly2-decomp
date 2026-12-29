/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"

s32 FGoalSearchDone(struct GOALSEARCH *goal) {
    return goal->state == -1;
}
