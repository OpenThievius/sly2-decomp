// SPDX-License-Identifier: GPL-3.0-or-later
#include "guardview.h"

s32 GrfStepCustomXps(struct STEPVIEW *pstep) {
    return (pstep->field_0x204 != 0) ? 0 : 7;
}
