/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "ps2inline.h"
#include "joy.h"
extern "C" float atan2f(float, float);
extern "C" float RadNormalize__Ff(float);
extern "C" void ComputeSinCos(float, float *, float *);
static inline float GMax(float a, float b) { return a < b ? b : a; }
extern "C" void UpdateVjoyStick(float radPan, JOY *pvjoy, float *px, float *py, float *prad, float *ps, float *psHold)
{
    float gSin, gCos;
    float x = *px;
    float y = *py;
    float sum = x * x + y * y;
    float len = Sqrt(sum);
    *ps = len;
    float hold = GMax(*psHold - 0.2f, 0.0f);
    *psHold = hold;
    if (*ps < hold || *ps == 0.0f) {
        ComputeSinCos((*prad - radPan) + 1.5707964f, &gSin, &gCos);
        float held = *psHold;
        *ps = held;
        *px = held * gCos;
        *py = *ps * gSin;
    } else {
        *prad = RadNormalize__Ff((atan2f(*py, *px) + radPan) - 1.5707964f);
        *psHold = *ps;
    }
}
