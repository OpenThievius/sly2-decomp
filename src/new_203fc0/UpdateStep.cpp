// SPDX-License-Identifier: GPL-3.0-or-later
#include "step.h"
#include "clock.h"
#include "clq.h"
#include "lm.h"
#include "sly2.h"
struct SO;
extern "C" void UpdateSo(SO *pso);
void UpdateStepPhys(STEP *);
extern "C" float atan2f(float, float);
float RadNormalize(float);
extern "C" CLQ D_002C3C80;
extern "C" LM g_2bbb60;

extern "C" void UpdateStep(STEP *pstep)
{
    UpdateSo(pstep);
    UpdateStepPhys(pstep);
    switch (pstep->fLock) {
    case 0: {
        MATRIX4 *pmatForY = pstep->PmatWorld();
        MATRIX4 *pmatForX = pstep->PmatWorld();
        float radCurrent = atan2f(pmatForY->mat[0][1], pmatForX->mat[0][0]);
        float dradHeading = RadNormalize(pstep->radHeading - radCurrent);
        float dradAbs = __builtin_fabsf(dradHeading);
        float uRun = D_002C3C80.g0 + dradAbs * (D_002C3C80.g1 + dradAbs * D_002C3C80.g2);
        float uMin = g_2bbb60.gMin;
        float uMax = g_2bbb60.gMax;
        if (uRun < uMin)
            uRun = uMin;
        else if (uMax < uRun)
            uRun = uMax;
        pstep->uTarget = uRun;
        break;
    }
    case 1:
    case -1: {
        pstep->uTarget = 1.0f;
        break;
    }
    }
    if (pstep->psoSurface != 0)
        pstep->tJump = g_2dded0.t;
}
