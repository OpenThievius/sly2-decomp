// SPDX-License-Identifier: GPL-3.0-or-later
#include "sohit.h"
#include "pmfarg.h"
#include "sw.h"
extern "C" {
void QueueSwCallback(SW *psw, SOHIT *pso, PMFARG, void *pother);
extern SW g_sw;
extern const PMFCONSTANT D_002A5630;
void SoHit_QueueTouch(SOHIT *pso, void *pother) {
    if (pso->fTouchQueued == 0) {
        PMFARG pmf = PMF_ARG(D_002A5630, D_002A5630.value);
        pso->fTouchQueued = 1;
        QueueSwCallback(&g_sw, pso, pmf, pother);
    }
}
}
