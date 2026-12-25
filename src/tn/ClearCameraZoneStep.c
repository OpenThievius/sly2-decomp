/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "tn.h"

/* Leaves the tunnel without a current camera step. */
void ClearCameraZoneStep(struct TN *tn) {
    tn->pstepCurrent = 0;
}
