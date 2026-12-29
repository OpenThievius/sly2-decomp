// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "tnfn.h"
extern LM g_lmCameraTilt;
float GLimitLm(LM *, float);
extern "C" float atan2f(float, float);
void UpdateStepXfWorld(TNFN *step)
{
    if (step->lmTilt.gMin == -3.402823466e+38f && step->lmTilt.gMax == 3.402823466e+38f) {
        float dx = step->dsOffset + step->aclq[0].g0;
        float dy = step->aclq[1].g0;
        float length = Sqrt(dx * dx + dy * dy);
        float tiltRaw = atan2f(step->aclq[2].g0, length);
        float tilt = GLimitLm(&g_lmCameraTilt, tiltRaw);
        step->lmTilt.gMax = tilt;
        step->lmTilt.gMin = tilt;
    }
}
