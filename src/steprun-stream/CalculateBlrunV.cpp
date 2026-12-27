// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "runblend.h"
extern QW g_2a2dd0;
/* the blend's velocity: each run's velocity, scaled by the run's weight and by its first step's length over the blend aseg's first */
extern "C" QW CalculateBlrunV(RUNBLEND *prunblend)
{
    float gLengthBlend = prunblend->pasegbl->pamrsgc->amrsg->gLength;
    QW velocity = g_2a2dd0;
    for (u32 irun = 0; irun < 2; irun++) {
        BLRUN *pblrun = &prunblend->abl[irun];
        float scale = pblrun->w * (((MRSG *)pblrun->amrsg)->gLength / gLengthBlend);
        VectorHolder s = VectorHolderFromFloat(scale);
        velocity = ScaleAddX(velocity, pblrun->velocity, s.m_q);
    }
    return velocity;
}
