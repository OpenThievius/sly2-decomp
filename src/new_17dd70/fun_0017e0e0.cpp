// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "stepguard.h"
#include "phys.h"
#include "clock.h"
#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"

struct PATHZONE;
struct LINK { u8 unknown_0x0[0x10]; PATHZONE *ppathzone; };

extern "C" {
QW PosLoWorld(void *);
float atan2f(float, float);
QW func_001C1EC0(GOALTARGET *, QW);
QW SetVectorCylind__FP6VECTORfff(float, float, float);
int func_001C0B50(PATHZONE *, QW, QW *);
void func_002562A8(GOALTARGET *);
void SetGoalTarget(GOAL *, GOALTARGET *);
}
extern "C" float g_2be76c;
/* GOALTARGET with its constructor: func_002562A8 builds the place (include/factory.h names it a constructor) */
struct GOALTARGETLOCAL : GOALTARGET { GOALTARGETLOCAL() { func_002562A8(this); } };
extern "C" float D_002BE770[16];

extern "C" void func_0017E0E0(GOALFLEE *pgoal)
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
        ppathzone = plink->ppathzone;
    float rad = atan2f(LaneYInGeneralRegister(dpos), LaneX(dpos));
    QW posBest = func_001C1EC0(&pgoto->target, posSelf);
    float dBest = 0.0f;
    for (unsigned int i = 0; i < 16; i++) {
        QW posProbe;
        posProbe = VectorAdd(posSelf, SetVectorCylind__FP6VECTORfff(rad + D_002BE770[i], g_2be76c, 0.0f));
        if (func_001C0B50(ppathzone, posProbe, (QW *)&posResult)) {
            float d = LaneX(SqrtX(SquaredLengthXy(VectorSub(*(QW *)&posResult, posThreat))));
            if (dBest < d) {
                dBest = d;
                posBest = *(QW *)&posResult;
            }
        }
    }
    GOALTARGETLOCAL target;
    target.pos = posBest;
    SetGoalTarget(pgoto, &target);
}
