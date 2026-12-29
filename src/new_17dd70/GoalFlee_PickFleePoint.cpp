// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "stepguard.h"
#include "phys.h"
#include "clock.h"
#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "link.h"
#include "pathzone.h"

struct PATHZONE;

extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
float atan2f(float, float);
QW ComputePolarOffset(float, float, float);
void ClearGoalTarget(GOALTARGET *);
void SetGoalTarget(GOALGOTO *pgoal, GOALTARGET *ptarget);
}
extern "C" float g_2be76c;
/* a GOALTARGET that ClearGoalTarget initializes */
struct GOALTARGETLOCAL : GOALTARGET { GOALTARGETLOCAL() { ClearGoalTarget(this); } };
extern "C" float g_adradFleeProbe[16];

extern "C" void GoalFlee_PickFleePoint(GOALFLEE *pgoal)
{
    pgoal->tTarget = g_2dded0.t;
    GOALGOTO *pgoto = (GOALGOTO *)pgoal->pgoalChild;
    VECTOR posResult;
    QW posThreat = PosLoWorld(pgoal->ptarget);
    QW posSelf = PosLoWorld(pgoal->pstep);
    QW dpos = VectorSub(posSelf, posThreat);
    PHYS *pphys = pgoal->pstep->pphys;
    LINK *plink = 0;
    if (pphys)
        plink = pphys->plink;
    PATHZONE *ppathzone = 0;
    if (plink)
        ppathzone = plink->zone;
    float radAway = atan2f(LaneYInGeneralRegister(dpos), LaneX(dpos));
    QW posBest = PosGoalTarget(&pgoto->target, posSelf);
    float dBest = 0.0f;
    for (unsigned int i = 0; i < 16; i++) {
        QW posProbe = VectorAdd(posSelf, ComputePolarOffset(radAway + g_adradFleeProbe[i], g_2be76c, 0.0f));
        if (FSnapPosToPathzone(ppathzone, posProbe, (QW *)&posResult)) {
            float d = LaneX(SqrtX(SquaredLengthXy(VectorSub(*(QW *)&posResult, posThreat))));
            if (d > dBest) {
                dBest = d;
                posBest = *(QW *)&posResult;
            }
        }
    }
    GOALTARGETLOCAL target;
    target.pos = posBest;
    SetGoalTarget(pgoto, &target);
}
