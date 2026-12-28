/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
struct STEP;

void SetStepRadTarget(struct STEP *pstep, float rad);

void SetStepRadTarget_thunk(void *pstep, float rad) {
    SetStepRadTarget(pstep, rad);
}
