// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "stepguard.h"
#include "clock.h"
#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"

extern "C" {
s32 FGoalAnimDone(struct GOALANIM *goal);
struct LO;
s128 PosLoWorld(LO *plo);
void func_0017E0E0(GOALFLEE *);
void func_0017E278(GOALFLEE *, int);
struct TARGETSLOT;
QW func_001C1EC0(TARGETSLOT *target, QW pos);
void func_001EEF98(GOAL *);
int func_001EF0A8(GOAL *);
int func_00208B38(STEPGUARD *, void *);
float func_00208BB0(void *pguard);
int func_00209098(STEPGUARD *);
extern const float RO_002BE760;
extern const float RO_002BE764;
extern const float RO_002BE768;
}

void func_0017DE50(GOALFLEE *pgoal)
{
    func_001EEF98(pgoal);
    for (;;) {
        int statePrevious = pgoal->state;
        if (func_001EF0A8(pgoal) != 0)
            break;
        switch (pgoal->state) {
        case 0:
            if (FGoalAnimDone((struct GOALANIM *)pgoal->pgoalChild) != 0)
                func_0017E278(pgoal, 1);
            break;
        case 1:
            if (func_00209098((STEPGUARD *)pgoal->pstep) != 0) {
                func_0017E278(pgoal, 2);
            } else {
                float dt = g_2dded0.dt;
                pgoal->field_0x40 -= dt;
                if (pgoal->field_0x40 <= 0.0f) {
                    void *palert = ((STEPGUARD *)pgoal->pstep)->Slot88();
                    if (palert == pgoal->ptarget && func_00208B38((STEPGUARD *)pgoal->pstep, palert) != 0)
                        pgoal->field_0x40 = func_00208BB0((STEPGUARD *)pgoal->pstep);
                    else
                        func_0017E278(pgoal, -1);
                }
            }
            break;
        case 2:
            if (func_00209098((STEPGUARD *)pgoal->pstep) == 0)
                func_0017E278(pgoal, 1);
            break;
        }
        if (pgoal->state == statePrevious)
            break;
    }
    if (pgoal->state != 1)
        return;
    GOALGOTO *pgoto = (GOALGOTO *)pgoal->pgoalChild;
    if (g_2dded0.t - pgoal->tTarget > RO_002BE760) {
        int fPick = 0;
        QW posTarget = func_001C1EC0((TARGETSLOT *)&pgoto->target, PosLoWorld(pgoal->pstep));
        if (LaneX(SqrtX(SquaredLengthXy(VectorSub(PosLoWorld(pgoal->pstep), posTarget)))) < RO_002BE764) {
            fPick = 1;
        } else {
            QW posSelf = PosLoWorld(pgoal->pstep);
            if (LaneX(SqrtX(SquaredLengthXy(VectorSub(posSelf, PosLoWorld(pgoal->ptarget))))) < RO_002BE768)
                fPick = 1;
        }
        if (fPick)
            func_0017E0E0(pgoal);
    }
}
