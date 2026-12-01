// SPDX-License-Identifier: GPL-3.0-or-later
#include "sohit.h"
#include "pmfarg.h"
#include "sw.h"
extern "C" {
struct PMF8 { u64 value; } __attribute__((packed)); /* a pointer to member function: 8 bytes, read whole (CancelSwCallbacks's PMF) */
void QueueSwCallback(SW *psw, SOHIT *pso, PMFARG, void *pother);
extern SW B_003DD490;
extern const PMF8 D_002A5630;
void func_0017F5B0(SOHIT *pso, void *pother) {
    if (pso->fTouchQueued == 0) {
        PMFARG pmf = PMF_ARG(D_002A5630, D_002A5630.value);
        pso->fTouchQueued = 1;
        QueueSwCallback(&B_003DD490, pso, pmf, pother);
    }
}
}
