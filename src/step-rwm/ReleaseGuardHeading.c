/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "guard.h"

void ReleaseGuardHeading(struct GUARDHEADING *pheading, struct GOAL *pgoal) {
    pheading->fHold = 0;
}
