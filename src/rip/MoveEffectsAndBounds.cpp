// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "rip.h"
#include "clock.h"
#include "vu0inline.h"
#include "ps2inline.h"

extern "C" void func_001F4B58(SO *);

/* Moves every started effect, then takes the box around all of them (now and one step before), grown by its margin,
   and the sphere the renderer tests. */
extern "C" void MoveEffectsAndBounds(RIPG *owner)
{
    DLI iterator;
    VECTOR box[3]; /* the least corner, the greatest corner, then the margin and the center */
    VectorHolder half;
    PushDli(&iterator, &owner->rips);
    float *low = box[0].f;
    float *high = box[1].f;
    low[2] = 3.4028235e38f;
    low[1] = 3.4028235e38f;
    low[0] = 3.4028235e38f;
    high[2] = -3.4028235e38f;
    high[1] = -3.4028235e38f;
    high[0] = -3.4028235e38f;
    for (RIP *effect = (RIP *)PvStep(&iterator); effect != 0; effect = (RIP *)PvStep(&iterator)) {
        float now = g_2dded0.t;
        float start = effect->tStart;
        if (start <= now)
            effect->Slot4();
        *(QW *)&box[0] = VectorMiniXyz(*(QW *)&box[0], VectorMiniXyz(effect->pos, effect->posPrev));
        *(QW *)&box[1] = VectorMaxXyz(*(QW *)&box[1], VectorMaxXyz(effect->pos, effect->posPrev));
    }
    float margin = owner->boundsMargin;
    if (margin != 0.0f) {
        box[2].f[2] = margin;
        box[2].f[1] = margin;
        box[2].f[0] = margin;
        *(QW *)&box[0] = VectorSub(*(QW *)&box[0], *(QW *)&box[2]);
        *(QW *)&box[1] = VectorSub(*(QW *)&box[1], *(QW *)&box[2]);
    }
    if (owner->poxa != 0) {
        half = VectorHolderFromFloat(0.5f);
        QW boxHigh = *(QW *)&box[1];
        QW boxLow = *(QW *)&box[0];
        QW center = BlendX(half.m_q, boxLow, half.m_q, boxHigh);
        owner->boundsMin = boxLow;
        owner->boundsMax = boxHigh;
        StoreLaneXWordMoved(&owner->boundsRadius, SqrtX(SquaredLength(VectorSub(center, boxHigh))));
        owner->boundsCenter = center;
        *(QW *)&box[2] = center;
        func_001F4B58(owner);
    }
    PopDli(&iterator);
}
