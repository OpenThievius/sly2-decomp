// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
#include "carry.h"
extern "C" {
void SetMurrayState(MURRAY *, int);
void TurnStepToLo(void *pstep, void *plo);

void StartMurrayLiftGuard(MURRAY *pmurray, LO *plo) {
    if (pmurray->field_0x13EC != 0) {
        pmurray->ploCarried = plo;
        pmurray->field_0x144C = 1;
        SetMurrayState(pmurray, MURRAYS_Lift);
        TurnStepToLo(pmurray, ((CARRY *)pmurray->ploCarried)->pso);
    }
}

}
