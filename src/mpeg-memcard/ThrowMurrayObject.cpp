// SPDX-License-Identifier: GPL-3.0-or-later
#include "carry.h"
#include "lo.h"
#include "murray.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "stepguard.h"

extern "C" {
void DetachMurrayObject(MURRAY *pmurray);
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void func_00209FB8(LO *plo);
s128 PosLoWorld(LO *plo);
QW GetSoDvGravity(LO *plo);
QW VelBallistic(QW position, QW target, QW gravity, float time);
void func_001F7A68(LO *plo, int mode);
}

extern "C" void ThrowMurrayObject(MURRAY *pmurray)
{
    DetachMurrayObject(pmurray);
    LO *ploThrown = ((CARRY *)pmurray->ploCarried)->pso;
    pmurray->ploCarried = 0;
    if ((int)(ploThrown->grfo >> 60) & 1) {
        if (FIsBasicDerivedFrom(ploThrown, CID_STEPGUARD))
            func_00209FB8(ploThrown);
        float distance = LaneX(SqrtX(SquaredLengthXy(VectorSub(PosLoWorld(ploThrown), pmurray->posThrowTarget))));
        float time = distance / pmurray->field_0x1414;
        QW position = PosLoWorld(ploThrown);
        QW target = pmurray->posThrowTarget;
        QW gravity = GetSoDvGravity(ploThrown);
        QW velocity = VelBallistic(position, target, gravity, time);
        ploThrown->Slot35(velocity);
        func_001F7A68(ploThrown, 2);
    }
}
