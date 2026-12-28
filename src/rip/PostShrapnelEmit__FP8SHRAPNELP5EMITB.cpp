// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "sly2.h"
#include "ps2inline.h"
#include "ripkinds.h"
#include "clq.h"
extern "C" {
struct EMITB;
void func_001CE9B8(struct RIP *effect, struct EMITB *record);
float GRandInRange(float, float);
extern LM g_2c1f78;  /* the range of the factor on its life */
extern CLQ g_2c1f80; /* the spin over its speed */
extern LM g_2bbb60;  /* the range 0 to 1 */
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

static inline float GEvaluateClq(CLQ *curve, float u)
{
    return curve->g0 + u * (curve->g1 + u * curve->g2);
}

/* Gives a spinning effect a random life, the record's bounce and a random spin that grows with its speed. */
void PostShrapnelEmit(SHRAPNEL *effect, EMITB *record)
{
    func_001CE9B8(effect, record);
    effect->dtLifetime = effect->dtLifetime * GRandInRange(g_2c1f78.gMin, g_2c1f78.gMax);
    float speed = LaneX(SqrtX(SquaredLength(effect->velocity)));
    effect->radiusBounce = record->emitrip.radiusBounce;
    effect->restitution = record->emitrip.restitution;
    effect->friction = record->emitrip.friction;
    float spinMax = GLimitLm(&g_2bbb60, GEvaluateClq(&g_2c1f80, speed)) * 10.0f;
    for (int axis = 0; axis < 3; axis++)
        ((float *)&effect->angularVelocity)[axis] = GRandInRange(-spinMax, spinMax);
}
