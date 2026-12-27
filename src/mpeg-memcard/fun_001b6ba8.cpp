// SPDX-License-Identifier: GPL-3.0-or-later
#include "lo.h"
#include "so.h"
#include "sly2.h"
#include "murray.h"
#include "joy.h"
extern "C" int FAsegaGone(ASEGA *);
extern "C" int FJtStuck(MURRAY *, float *, float);
extern "C" void SetMurrayState(MURRAY *, int);
extern "C" QW ComputePolarOffset(float, float, float);
extern "C" void WarpJtToSafePoint(MURRAY *, int);
extern "C" void func_001B6DA8(MURRAY *, int);
extern "C" float D_002BF730;
extern "C" float D_002C09A0;
extern "C" void func_001B6BA8(MURRAY *pmurray)
{
    int state;
    for (;;) {
        int stateStart = pmurray->field_0x13D8;
        if (pmurray->field_0x1030 == 0 || FAsegaGone((ASEGA *)pmurray->field_0x1030)) {
            SetMurrayState(pmurray, 0);
        } else if (pmurray->field_0x13D8 == 1) {
            if (pmurray->field_0x13E4 != 0) {
                func_001B6DA8(pmurray, 2);
            } else if (FJtStuck(pmurray, &pmurray->field_0x131C, pmurray->field_0x13DC)) {
                WarpJtToSafePoint(pmurray, 0);
            }
        }
        state = pmurray->field_0x13D8;
        if (state == stateStart || state == -1)
            break;
    }
    if (state < 2) {
        if (state >= 0) {
            JOY *pjoy = pmurray->pjoy;
            pmurray->velGoal = ComputePolarOffset(pjoy->radStick + 3.1415927f, D_002C09A0 * D_002BF730 * pjoy->uStick, 0.0f);
        }
    }
}
