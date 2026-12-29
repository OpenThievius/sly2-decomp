// SPDX-License-Identifier: GPL-3.0-or-later
#include "lo.h"
#include "so.h"
#include "sly2.h"
#include "murray.h"
#include "joy.h"
extern "C" s32 FAsegaGone(ASEGA *asega);
struct JT;
extern "C" int FJtStuck(JT *pjt, float *ptStuck, float tState);
extern "C" void SetMurrayState(MURRAY *, int);
extern "C" QW ComputePolarOffset(float, float, float);
struct JT;
struct SAFEPT;
extern "C" void WarpJtToSafePoint(JT *pjt, SAFEPT *ppoint);
extern "C" void SetMurrayFlopState(MURRAY *, int);
extern "C" float g_svMurrayFlopMax;
extern "C" float D_002C09A0;
extern "C" void UpdateMurrayFlop(MURRAY *pmurray)
{
    int flops;
    for (;;) {
        int flopsStart = pmurray->field_0x13D8;
        if (pmurray->field_0x1030 == 0 || FAsegaGone((ASEGA *)pmurray->field_0x1030)) {
            SetMurrayState(pmurray, MURRAYS_Stand);
        } else if (pmurray->field_0x13D8 == 1) {
            if (pmurray->field_0x13E4 != 0) {
                SetMurrayFlopState(pmurray, 2);
            } else if (FJtStuck(pmurray, &pmurray->field_0x131C, pmurray->field_0x13DC)) {
                WarpJtToSafePoint(pmurray, 0);
            }
        }
        flops = pmurray->field_0x13D8;
        if (flops == flopsStart || flops == -1)
            break;
    }
    if (flops < 2) {
        if (flops >= 0) {
            JOY *pjoy = pmurray->pjoy;
            pmurray->velGoal = ComputePolarOffset(pjoy->radStick + 3.1415927f, D_002C09A0 * g_svMurrayFlopMax * pjoy->uStick, 0.0f);
        }
    }
}
