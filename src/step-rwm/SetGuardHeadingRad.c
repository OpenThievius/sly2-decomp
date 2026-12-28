/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "guard.h"

void SetStepRadTarget(struct STEP *pstep, float rad);

void SetGuardHeadingRad(struct GUARDHEADING *pheading, f32 radTarget) {
    if (pheading->fHold == 0) {
        SetStepRadTarget(pheading->pstep, radTarget);
    }
}
