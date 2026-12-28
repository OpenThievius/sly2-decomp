/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "guard.h"

void HoldGuardHeading(struct GUARDHEADING *pheading, struct GOAL *pgoal) {
    pheading->fHold = 1;
}
