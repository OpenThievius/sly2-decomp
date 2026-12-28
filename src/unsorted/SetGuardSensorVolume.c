/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "guardview.h"

void SetGuardSensorVolume(struct STEPGUARDVIEW *guard, void *pvolume) {
    guard->psensor->pvolume = pvolume;
}
