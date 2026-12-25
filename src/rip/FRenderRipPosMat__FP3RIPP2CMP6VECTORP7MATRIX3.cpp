// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "clock.h"
#include "vu0inline.h"
#include "sly2.h"
#include "rip.h"
#include "alo.h"
#include "cm.h"
#include "rows3.h"

struct MATRIX44 { float mat[4][4]; } __attribute__((aligned(16)));
extern "C" LM g_2bbb60;
extern "C" int FInsideCmFrustrum(CM *, QW, QW);
extern "C" int FInsideCmMrd(CM *, QW, float *, float);
extern "C" MATRIX44 func_0011C288(QW, ROWS3 *, float);
extern "C" void func_001A5EE8(ALO *, MATRIX44 *, float, float);

static inline float Quadratic(RIPQUADRATIC *curve, float u)
{
    return curve->c0 + u * (curve->c1 + u * curve->c2);
}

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
int FRenderRipPosMat__FP3RIPP2CMP6VECTORP7MATRIX3(RIP *effect, QW pos, ROWS3 *rotation)
{
    if (effect->palo == 0)
        return 1;
    float lifetime = effect->dtLifetime;
    if (lifetime <= 0.0f)
        return 0;
    float lifeFraction = (g_2dded0.t - effect->tStart) / lifetime;
    float opacity = GLimitLm(&g_2bbb60, Quadratic(&effect->scale, lifeFraction));
    float size = Quadratic(&effect->radius, lifeFraction);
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
    MATRIX44 world;
    MATRIX44 built = func_0011C288(pos, rotation, size);
    world = built;
    func_001A5EE8(effect->palo, &world, opacity * distanceFade, 1.0f);
    return 1;
}
