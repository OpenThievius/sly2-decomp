// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "rip.h"
#include "clock.h"
#include "vu0inline.h"
#include "ps2inline.h"

extern "C" void func_001F4B58(SO *);

/* The box around every particle of the group (now and one step before), grown by its margin, then the sphere the renderer tests. */
extern "C" void ProjectRipgTransform(RIPG *pripg)
{
    DLI iterator;
    VECTOR abox[3]; /* the least corner, the greatest corner, then the margin and the center */
    VectorHolder half;
    PushDli(&iterator, &pripg->rips);
    float *plow = abox[0].f;
    float *phigh = abox[1].f;
    plow[2] = 3.4028235e38f;
    plow[1] = 3.4028235e38f;
    plow[0] = 3.4028235e38f;
    phigh[2] = -3.4028235e38f;
    phigh[1] = -3.4028235e38f;
    phigh[0] = -3.4028235e38f;
    for (RIP *rip = (RIP *)PvStep(&iterator); rip != 0; rip = (RIP *)PvStep(&iterator)) {
        float now = g_2dded0.t;
        float tStart = rip->tStart;
        if (tStart <= now)
            rip->Slot4();
        *(QW *)&abox[0] = VectorMiniXyz(*(QW *)&abox[0], VectorMiniXyz(rip->pos, rip->posPrev));
        *(QW *)&abox[1] = VectorMaxXyz(*(QW *)&abox[1], VectorMaxXyz(rip->pos, rip->posPrev));
    }
    float margin = pripg->boundsMargin;
    if (margin != 0.0f) {
        abox[2].f[2] = margin;
        abox[2].f[1] = margin;
        abox[2].f[0] = margin;
        *(QW *)&abox[0] = VectorSub(*(QW *)&abox[0], *(QW *)&abox[2]);
        *(QW *)&abox[1] = VectorSub(*(QW *)&abox[1], *(QW *)&abox[2]);
    }
    if (pripg->poxa != 0) {
        half = VectorHolderFromFloat(0.5f);
        QW highValue = *(QW *)&abox[1];
        QW lowValue = *(QW *)&abox[0];
        QW center = BlendX(half.m_q, lowValue, half.m_q, highValue);
        pripg->boundsMin = lowValue;
        pripg->boundsMax = highValue;
        StoreLaneXWordMoved(&pripg->boundsRadius, SqrtX(SquaredLength(VectorSub(center, highValue))));
        pripg->boundsCenter = center;
        *(QW *)&abox[2] = center;
        func_001F4B58(pripg);
    }
    PopDli(&iterator);
}
