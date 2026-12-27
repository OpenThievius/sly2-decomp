// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "clock.h"
#include "vu0inline.h"
#include "sly2.h"
#include "rip.h"
#include "alo.h"
#include "cm.h"
#include "matrix3q.h"

extern "C" LM g_2bbb60;
extern "C" int FInsideCmFrustrum(CM *, QW, QW);
extern "C" MATRIX4 func_0011C288(QW, MATRIX3Q *, float);
struct LO;
extern "C" void func_001A5EE8(LO *lo, MATRIX4 *world, float uAlpha, float uAlphaOther);

static inline float GLimitLm(LM *range, float g)
{
    float low = range->gMin;
    float high = range->gMax;
    if (g < low)
        return low;
    if (high < g)
        return high;
    return g;
}

/* Draws the object the effect shows at a place and rotation, sized and faded by its curves at this point of its life. Returns 0 when there is
   nothing left to draw: its life is not set, or it is too far away. */
int DrawEffectAt(RIP *effect, QW pos, MATRIX3Q *rotation)
{
    if (effect->palo == 0)
        return 1;
    float lifetime = effect->dtLifetime;
    if (lifetime <= 0.0f)
        return 0;
    float lifeFraction = (g_2dded0.t - effect->tStart) / lifetime;
    float opacity = GLimitLm(&g_2bbb60, effect->scale.At(lifeFraction));
    float size = effect->radius.At(lifeFraction);
    QW offset = VectorSub(pos, B_002DDF40.mat.row[3]);
    union { QW q; float f[4]; } extent;
    extent.q = QuadFromFloat(size * 100.0f);
    if (!FInsideCmFrustrum(&B_002DDF40, offset, extent.q))
        return 1;
    float distanceFade;
    if (!FInsideCmMrd(&B_002DDF40, offset, &distanceFade, effect->palo->radius))
        return 0;
    if (opacity < 0.0001f && size < 0.0001f)
        return 1;
    MATRIX4 world;
    MATRIX4 built = func_0011C288(pos, rotation, size);
    world = built;
    func_001A5EE8(effect->palo, &world, opacity * distanceFade, 1.0f);
    return 1;
}
