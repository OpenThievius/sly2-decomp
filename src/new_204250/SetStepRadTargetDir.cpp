// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "sly2.h"

struct STEP;
extern "C" void SetStepRadTarget(STEP *pstep, float rad);
extern "C" float atan2f(float y, float x);

extern "C" void SetStepRadTargetDir(STEP *pstep, QW delta)
{
    float dy = LaneYInGeneralRegister(delta);
    float dx = LaneX(delta);
    SetStepRadTarget(pstep, atan2f(dy, dx));
}
