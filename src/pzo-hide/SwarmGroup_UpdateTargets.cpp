// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "pzo_hide.h"
#ifndef __mips__
#include <math.h> /* fabsf on a host */
#endif
struct CRV;
extern "C" f32 SMaxCrv(struct CRV *crv);
static inline float GClamp(float value, float lower, float upper)
{
    if (value < lower)
        return lower;
    if (upper < value)
        return upper;
    return value;
}

extern "C" void SwarmGroup_UpdateTargets(void *pswarm, SWARMGROUP *pgroup)
{
    float sCurve = SMaxCrv(pgroup->pcrv);
    float gapMax = (sCurve * 0.5f) / (float)pgroup->alive;
    float gap = pgroup->gap < gapMax ? pgroup->gap : gapMax;
    int index = 0;
    for (SWARMRIDER *prider = (SWARMRIDER *)pgroup->dl.head; prider; prider = (SWARMRIDER *)prider->dle.next) {
        int remaining = pgroup->alive - index - 1;
        float fraction = (pgroup->target - prider->sTargetMin) / (prider->sTargetMax - prider->sTargetMin);
        fraction = GClamp(fraction, 0.0f, 1.0f);
        float value = (1.0f - fraction) * prider->sSlotMin + fraction * prider->sSlotMax;
        float lower = ((float)index + (float)index + 1.0f) * gap;
        float upper = sCurve - (((float)remaining + (float)remaining) + 1.0f) * gap;
        value = GClamp(value, lower, upper);
        prider->sGoal = value;
        value = (prider->sSlotMin + prider->sSlotMax) * 0.5f;
        prider->priority = -fabsf(value - pgroup->target);
        index++;
    }
}
