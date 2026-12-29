// SPDX-License-Identifier: GPL-3.0-or-later
#include "tn.h"
#include "pmfarg.h"
#include "sw.h"
extern "C" {

void QueueSwCallback(SW *, TN *, PMFARG, s32);
void UpdateLo(LO *);
extern SW g_sw;
extern const PMFCONSTANT g_pmfUpdateCameraZoneState;

// Queues the callback that works out the tunnel's state, unless it is forced off.
void UpdateCameraZone(TN *tn) {
    UpdateLo(tn);
    if (tn->tnsOverride != 0) {
        QueueSwCallback(&g_sw, tn, PMF_ARG(g_pmfUpdateCameraZoneState, g_pmfUpdateCameraZoneState.value), 0);
    }
}
}
