// SPDX-License-Identifier: GPL-3.0-or-later
#include "carry.h"
#include "lo.h"
#include "murray.h"
#include "vu0inline.h"
#include "ps2inline.h"

extern "C" {
void DetachMurrayObject(MURRAY *pmurray);
int FIsBasicDerivedFrom(LO *plo, int type);
void func_00209FB8(LO *plo);
QW PosLoWorld(LO *plo);
QW GetSoDvGravity(LO *plo);
QW VelBallistic(QW position, QW target, QW gravity, float time);
void func_001F7A68(LO *plo, int mode);
}

extern "C" void ThrowMurrayObject(MURRAY *pmurray)
{
    DetachMurrayObject(pmurray);
    LO *plo = ((CARRY *)pmurray->ploCarried)->pso;
    pmurray->ploCarried = 0;
    if ((int)(plo->grfo >> 60) & 1) {
        if (FIsBasicDerivedFrom(plo, 0x38))
            func_00209FB8(plo);
        float distance = LaneX(SqrtX(SquaredLengthXy(VectorSub(PosLoWorld(plo), pmurray->posThrowTarget))));
        float time = distance / pmurray->field_0x1414;
        QW position = PosLoWorld(plo);
        QW target = pmurray->posThrowTarget;
        QW gravity = GetSoDvGravity(plo);
        QW velocity = VelBallistic(position, target, gravity, time);
        plo->Slot35(velocity);
        func_001F7A68(plo, 2);
    }
}
