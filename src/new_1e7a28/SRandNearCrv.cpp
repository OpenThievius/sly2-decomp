// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "crv.h"
#include "lm.h"
#include "ps2inline.h"

extern "C" {
f32 SMaxCrv(struct CRV *crv);
float SWrapCrv(CRV *crv, float s);
float GRandInRange(float, float);
extern int g_2c3650;
}

static inline float GLimit(float g, float gMin, float gMax)
{
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}

/* a random arc length within `ds` of `s` on the curve. g_2c3650 picks the spread: uniform (0), towards the middle (1),
   towards the middle and both ends (2) or towards the ends (3) */
float SRandNearCrv(CRV *pcrv, float s, float ds)
{
    LM range;
    if (pcrv->closed) {
        range.gMin = s - ds;
        range.gMax = s + ds;
    } else {
        float sMax = SMaxCrv(pcrv);
        float sMid = GLimit(s, ds, sMax - ds);
        range.gMin = sMid - ds >? 0.0f;
        range.gMax = sMid + ds <? sMax;
    }
    float g = GRandInRange(-1.0f, 1.0f);
    switch (g_2c3650) {
    case 0:
        break;
    case 1:
        g = g * __builtin_fabsf(g);
        break;
    case 2:
        g = g > 0.0f ? g * g * (3.0f - 2.0f * g) : g * g * (-3.0f - 2.0f * g);
        break;
    case 3:
        g = g > 0.0f ? Sqrt(g) : -Sqrt(-g);
        break;
    }
    g = g * 0.5f + 0.5f;
    float sRand = (1.0f - g) * range.gMin + g * range.gMax;
    if (pcrv->closed)
        sRand = SWrapCrv(pcrv, sRand);
    return sRand;
}
