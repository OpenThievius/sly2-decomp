/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "guardview.h"

struct SENSOR *GetGuardSensor(struct STEPGUARDVIEW *guard) {
    return guard->psensor;
}
