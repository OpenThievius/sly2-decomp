// SPDX-License-Identifier: GPL-3.0-or-later
#include "sohit.h"
#include "pmfarg.h"
#include "sw.h"
extern "C" {
void CancelSwCallbacks(SW *psw, u32 grf, SOHIT *pso, PMFARG, int nArg);
extern SW g_sw;
extern const PMFCONSTANT D_002A5638;
void SoHit_ResetState(SOHIT *pso) {
    pso->hp = pso->hpMax;
    if (pso->fTouchQueued != 0) {
        CancelSwCallbacks(&g_sw, 1, pso, PMF_ARG(D_002A5638, D_002A5638.value), 0);
    }
}
}
