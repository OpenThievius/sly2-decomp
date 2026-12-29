// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "murray.h"
#include "carry.h"
extern "C" void SetMurrayState(MURRAY *, int);
extern "C" s32 FAsegaGone(ASEGA *asega);
extern "C" void UpdateMurrayLift(MURRAY *pmurray)
{
    int liftState;
    for (;;) {
        liftState = pmurray->field_0x1450;
        switch (liftState) {
        case -1: break;
        case 1:
            if (pmurray->field_0x1448) {
                if (!pmurray->ploCarried) {
                    SetMurrayState(pmurray, MURRAYS_Stand);
                } else {
                    u64 fInWorld = (((CARRY *)pmurray->ploCarried)->pso->grfo >> 60) & 1;
                    if (!fInWorld) {
                        SetMurrayState(pmurray, MURRAYS_Stand);
                        pmurray->ploCarried = 0;
                    }
                }
            }
            break;
        case 2:
            if (FAsegaGone((ASEGA *)pmurray->field_0x1030))
                SetMurrayState(pmurray, MURRAYS_Carry);
            break;
        }
        if (pmurray->field_0x1450 == liftState || pmurray->field_0x1450 == -1)
            return;
    }
}
