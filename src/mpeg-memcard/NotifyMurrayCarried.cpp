// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "lo.h"
#include "so.h"
#include "murray.h"
#include "carry.h"
#include "step_rwm_api.h"
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern "C" void NotifyMurrayCarried(MURRAY *pmurray, int fTake)
{
    func_00205D10();
    if (fTake) {
        CARRY *pcarry = (CARRY *)pmurray->ploCarried;
        if (pcarry) {
            SO *pso = pcarry->pso;
            if (pso) {
                pmurray->field_0xF1C = pso;
                pso->Slot21(0);
                if (FIsBasicDerivedFrom(pmurray->field_0xF1C, 0x33)) {
                    STEP *pstep = (STEP *)pmurray->field_0xF1C;
                    pstep->Slot87(fTake);
                }
            }
        }
    } else {
        SO *pso = pmurray->field_0xF1C;
        if (pso) {
            pso->Slot21(1);
            if (FIsBasicDerivedFrom(pmurray->field_0xF1C, 0x33)) {
                STEP *pstep = (STEP *)pmurray->field_0xF1C;
                pstep->Slot87(0);
            }
            pmurray->field_0xF1C = 0;
        }
    }
}
