// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "crv.h"
#include "lm.h"
#include "ps2inline.h"

extern "C" {
float SMaxCrv(CRV *);
float SWrapCrv(float, CRV *);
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

/* a random arc length within `ds` of `s` on the curve: the middle is likelier, by the shape g_2c3650 picks */
float SRandNearCrv(CRV *pcrv, float s, float ds)
{
    LM lm;
    if (pcrv->closed) {
        lm.gMin = s - ds;
        lm.gMax = s + ds;
    } else {
        float sMax = SMaxCrv(pcrv);
        float sMid = GLimit(s, ds, sMax - ds);
        lm.gMin = sMid - ds >? 0.0f;
        lm.gMax = sMid + ds <? sMax;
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
    float sRand = (1.0f - g) * lm.gMin + g * lm.gMax;
    if (pcrv->closed)
        sRand = SWrapCrv(sRand, pcrv);
    return sRand;
}
