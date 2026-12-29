/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "guardview.h"

void SetGuardCurrentTarget(struct STEPGUARDVIEW *guard, s32 value) {
    guard->field_0x390 = value;
}
