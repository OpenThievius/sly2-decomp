// SPDX-License-Identifier: GPL-3.0-or-later
#include "clock.h"
#include "sly2.h"
#include "goal.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "stepguard.h"
#include "goals.h"
extern "C" {
int FGoalAnimDone(void *);
QW PosLoWorld(void *);
void func_0017E0E0(GOALFLEE *);
void func_0017E278(GOALFLEE *, int);
QW func_001C1EC0(void *, QW);
void func_001EEF98(GOALFLEE *);
int func_001EF0A8(GOALFLEE *);
int func_00208B38(void *, void *);
float func_00208BB0(void *);
int func_00209098(void *);
extern const float RO_002BE760;
extern const float RO_002BE764;
extern const float RO_002BE768;

}
extern "C" void func_0017DE50(GOALFLEE *pgoal)
{
    int nState;
    func_001EEF98(pgoal);
    while (nState = pgoal->state, func_001EF0A8(pgoal) == 0) {
        switch (pgoal->state) {
        case 0:
            if (FGoalAnimDone(pgoal->pgoalChild) != 0)
                func_0017E278(pgoal, 1);
            break;
        case 1:
            if (func_00209098(pgoal->pstep) != 0)
                func_0017E278(pgoal, 2);
            else {
                float elapsed = g_2dded0.dt;
                float remaining = pgoal->field_0x40 - elapsed;
                pgoal->field_0x40 = remaining;
                if (remaining <= 0.0f) {
                    void *result = ((STEPGUARD *)pgoal->pstep)->Slot88();
                    if (result == pgoal->ptarget && func_00208B38(pgoal->pstep, result) != 0)
                        pgoal->field_0x40 = func_00208BB0(pgoal->pstep);
                    else
                        func_0017E278(pgoal, -1);
                }
            }
            break;
        case 2:
            if (func_00209098(pgoal->pstep) == 0)
                func_0017E278(pgoal, 1);
            break;
        }
        if (pgoal->state == nState)
            break;
    }
    if (pgoal->state == 1 && RO_002BE760 < g_2dded0.t - pgoal->tTarget) {
        int near = 0;
        void *anim = (char *)pgoal->pgoalChild + 0x40;
        QW second = func_001C1EC0(anim, PosLoWorld(pgoal->pstep));
        QW delta = VectorSub(PosLoWorld(pgoal->pstep), second);
        if (LaneX(SqrtX(SquaredLengthXy(delta))) < RO_002BE764)
            near = 1;
        else {
            QW guardPosition = PosLoWorld(pgoal->pstep);
            QW targetPosition = PosLoWorld(pgoal->ptarget);
            if (LaneX(SqrtX(SquaredLengthXy(VectorSub(guardPosition, targetPosition)))) < RO_002BE768)
                near = 1;
        }
        if (near != 0)
            func_0017E0E0(pgoal);
    }
}
