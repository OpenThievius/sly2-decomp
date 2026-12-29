// SPDX-License-Identifier: GPL-3.0-or-later
#include "dl.h"
#include "sly2.h"
#include "sw.h"
#include "murray.h"
#include "xfm.h"
#include "ps2inline.h"
#include "vu0inline.h"

/* a target: it is in the world's target list (SW::dlTarget) */
struct TGTLOBASE : XFM {
    /* 0xE0 */ DLE dleList;
    /* 0xE8 */ u32 grf;
};

#ifdef __mips__
extern DL g_sw_dlTarget;
#else
extern SW g_sw;
#define g_sw_dlTarget (g_sw.dlTarget)
#endif
extern float g_uMurrayThrowRangeScale;
extern float g_radMurrayThrowOffMax;

static const float THROW_DISTANCE_MIN = 150.0f;
static const float THROW_HEIGHT_MAX = 500.0f;

extern "C" {
struct LIFTPT;
struct ATTACHPT;
s32 func_00184380(struct LIFTPT *plift, struct ATTACHPT *pattach);
struct LO;
s128 PosLoWorld(LO *plo);
float atan2f(float, float);
float RadYawSo(SO *);
QW ComputePolarOffset(float, float, float);
}
float RadNormalize(float);

extern "C" void ChooseMurrayThrowTarget(MURRAY *pmurray)
{
    CListWalk walk(&g_sw_dlTarget);
    TGTLOBASE *ptargetBest = 0;
    float distanceBest = pmurray->field_0x1410 * g_uMurrayThrowRangeScale;
    for (TGTLOBASE *ptarget = (TGTLOBASE *)g_sw_dlTarget.head; ptarget; ptarget = (TGTLOBASE *)ptarget->dleList.next) {
        if ((ptarget->grf & 0x10000) == 0)
            continue;
        if (func_00184380((LIFTPT *)pmurray->ploCarried, (ATTACHPT *)ptarget))
            continue;
        QW posTarget = PosLoWorld(ptarget);
        QW offset = VectorSub(posTarget, PosLoWorld(pmurray));
        float distance = LaneX(SqrtX(SquaredLengthXy(offset)));
        if (distanceBest < distance)
            continue;
        if (distance < THROW_DISTANCE_MIN)
            continue;
        if (THROW_HEIGHT_MAX < LaneZInGeneralRegister(offset))
            continue;
        float radTarget = atan2f(LaneYInGeneralRegister(offset), LaneXMoved(offset));
        float radOff = RadNormalize(radTarget - RadYawSo(pmurray));
        if (g_radMurrayThrowOffMax < __builtin_fabsf(radOff))
            continue;
        ptargetBest = ptarget;
        distanceBest = distance;
        pmurray->posThrowTarget = PosLoWorld(ptargetBest);
    }
    if (ptargetBest == 0) {
        QW posMurray = PosLoWorld(pmurray);
        pmurray->posThrowTarget = VectorAdd(posMurray, ComputePolarOffset(pmurray->radHeading, pmurray->field_0x1410, 0.0f));
    }
}
