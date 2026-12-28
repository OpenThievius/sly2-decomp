// SPDX-License-Identifier: GPL-3.0-or-later
#include "carry.h"
#include "lo.h"
#include "murray.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "stepguard.h"
#include "so_api.h"

extern "C" {
void DetachMurrayObject(MURRAY *pmurray);
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void NotifyGuardThrown(STEPGUARD *pguard);
s128 PosLoWorld(LO *plo);
QW GetSoDvGravity(SO *pso);
QW VelBallistic(QW position, QW target, QW gravity, float time);
}

extern "C" void ThrowMurrayObject(MURRAY *pmurray)
{
    DetachMurrayObject(pmurray);
    LO *ploThrown = ((CARRY *)pmurray->ploCarried)->pso;
    pmurray->ploCarried = 0;
    if ((int)(ploThrown->grfo >> 60) & 1) {
        if (FIsBasicDerivedFrom(ploThrown, CID_STEPGUARD))
            NotifyGuardThrown((STEPGUARD *)ploThrown);
        float distance = LaneX(SqrtX(SquaredLengthXy(VectorSub(PosLoWorld(ploThrown), pmurray->posThrowTarget))));
        float time = distance / pmurray->field_0x1414;
        QW position = PosLoWorld(ploThrown);
        QW target = pmurray->posThrowTarget;
        QW gravity = GetSoDvGravity((SO *)ploThrown);
        QW velocity = VelBallistic(position, target, gravity, time);
        ploThrown->Slot35(velocity);
        SetSoImpactKind((SO *)ploThrown, 2);
    }
}
