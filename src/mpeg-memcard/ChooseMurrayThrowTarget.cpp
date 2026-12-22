// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
#include "murray.h"
#include "xfm.h"
#include "ps2inline.h"
#include "vu0inline.h"

/* the Target class of break-text/InitTarget_file.cpp: an XFM whose own fields start at 0xE0 (BuildJtTargetList's TGTLOBASE) */
struct TGTLOBASE : XFM {
    /* 0xE0 */ DLE dleList;
    /* 0xE8 */ u32 grf;
};

#ifdef __mips__
extern DL B_003E13B4;
#else
extern SW B_003DD490;
#define B_003E13B4 (B_003DD490.dlTarget)
#endif
extern float D_002C0984;
extern float D_002C0988;

extern "C" {
s32 func_00184380(LO *, LO *);
QW PosLoWorld(LO *);
float atan2f(float, float);
float RadYawSo(SO *);
QW SetVectorCylind__FP6VECTORfff(float, float, float);
}
float RadNormalize(float);

extern "C" void ChooseMurrayThrowTarget(MURRAY *pmurray)
{
    VECTOR vecUnused; // frame: retail has an untouched 16-byte slot at sp+0
    TGTLOBASE *ptargetBest = 0;
    float distanceBest = pmurray->field_0x1410 * D_002C0984;
    for (TGTLOBASE *ptarget = (TGTLOBASE *)B_003E13B4.head; ptarget; ptarget = (TGTLOBASE *)ptarget->dleList.next) {
        if ((ptarget->grf & 0x10000) == 0)
            continue;
        if (func_00184380(pmurray->ploCarried, ptarget))
            continue;
        QW posTarget = PosLoWorld(ptarget);
        QW offset = VectorSub(posTarget, PosLoWorld(pmurray));
        float distance = LaneX(SqrtX(SquaredLengthXy(offset)));
        if (distanceBest < distance)
            continue;
        if (distance < 150.0f)
            continue;
        if (500.0f < LaneZInGeneralRegister(offset))
            continue;
        float radTarget = atan2f(LaneYInGeneralRegister(offset), LaneXMoved(offset));
        float radOff = RadNormalize(radTarget - RadYawSo(pmurray));
        if (D_002C0988 < __builtin_fabsf(radOff))
            continue;
        ptargetBest = ptarget;
        distanceBest = distance;
        pmurray->posThrowTarget = PosLoWorld(ptargetBest);
    }
    if (ptargetBest == 0) {
        QW posMurray = PosLoWorld(pmurray);
        pmurray->posThrowTarget = VectorAdd(posMurray, SetVectorCylind__FP6VECTORfff(pmurray->radHeading, pmurray->field_0x1410, 0.0f));
    }
}
