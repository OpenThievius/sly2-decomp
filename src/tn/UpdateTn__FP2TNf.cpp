// SPDX-License-Identifier: GPL-3.0-or-later
#include "tn.h"
#include "pmfarg.h"
#include "sw.h"
extern "C" {
struct PMF8 { u64 value; } __attribute__((packed)); /* a pointer to member function: 8 bytes, read whole (CancelSwCallbacks's PMF) */

void QueueSwCallback(SW *, TN *, PMFARG, s32);
void UpdateLo(LO *);
extern SW B_003DD490;
extern const PMF8 D_002A96F0;

// Queues the callback that works out the tunnel's state, unless it is forced off.
void UpdateTn__FP2TNf(TN *tn) {
    UpdateLo(tn);
    if (tn->tnsOverride != 0) {
        QueueSwCallback(&B_003DD490, tn, PMF_ARG(D_002A96F0, D_002A96F0.value), 0);
    }
}
}
