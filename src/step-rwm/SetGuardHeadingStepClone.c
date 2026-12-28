/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "guard.h"

void SetGuardHeadingStepClone(struct GUARDHEADING *pheading, struct STEP *pstep) {
    pheading->pstep = pstep;
}
