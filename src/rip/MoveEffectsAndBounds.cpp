// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "rip.h"
#include "clock.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "so.h"
#include "vectorquad.h"

#define FLT_MAX 3.4028235e38f

/* Moves every started effect, then takes the box around all of them (now and one step before), moved by the owner's margin,
   and the sphere the renderer tests. */
// Bug: the margin is subtracted from the greatest corner as from the least one, so the box shifts instead of growing.
extern "C" void MoveEffectsAndBounds(RIPG *owner)
{
    DLI iterator;
    VECTORQUAD box[3]; /* the least corner, the greatest corner, then the margin and the center */
    VectorHolder half;
    PushDli(&iterator, &owner->rips);
    float *low = box[0].v.f;
    float *high = box[1].v.f;
    low[2] = FLT_MAX;
    low[1] = FLT_MAX;
    low[0] = FLT_MAX;
    high[2] = -FLT_MAX;
    high[1] = -FLT_MAX;
    high[0] = -FLT_MAX;
    for (RIP *effect = (RIP *)PvStep(&iterator); effect != 0; effect = (RIP *)PvStep(&iterator)) {
        float now = g_2dded0.t;
        float start = effect->tStart;
        if (start <= now)
            effect->Slot4();
        box[0].q = VectorMiniXyz(box[0].q, VectorMiniXyz(effect->pos, effect->posPrev));
        box[1].q = VectorMaxXyz(box[1].q, VectorMaxXyz(effect->pos, effect->posPrev));
    }
    float margin = owner->boundsMargin;
    if (margin != 0.0f) {
        box[2].v.f[2] = margin;
        box[2].v.f[1] = margin;
        box[2].v.f[0] = margin;
        box[0].q = VectorSub(box[0].q, box[2].q);
        box[1].q = VectorSub(box[1].q, box[2].q);
    }
    if (owner->poxa != 0) {
        half = VectorHolderFromFloat(0.5f);
        QW boxHigh = box[1].q;
        QW boxLow = box[0].q;
        QW center = BlendX(half.m_q, boxLow, half.m_q, boxHigh);
        owner->boundsMin = boxLow;
        owner->boundsMax = boxHigh;
        StoreLaneXWordMoved(&owner->boundsRadius, SqrtX(SquaredLength(VectorSub(center, boxHigh))));
        owner->boundsCenter = center;
        box[2].q = center;
        QueueSoOxaRecalc(owner);
    }
    PopDli(&iterator);
}
