// SPDX-License-Identifier: GPL-3.0-or-later
#include "tn.h"
#include "pmfarg.h"
#include "sw.h"
extern "C" {
struct PMF8 { u64 value; } __attribute__((packed)); /* a pointer to member function: 8 bytes, read whole (CancelSwCallbacks's PMF) */
void CancelSwCallbacks(SW *, u32, TN *, PMFARG, s32);
void RemoveLoHierarchy(LO *);
extern SW B_003DD490;
extern const PMF8 D_002A96E8;

// Takes the tunnel out of the world and cancels its queued callback.
void UnregisterCameraZone(TN *tn) {
    RemoveLoHierarchy(tn);
    CancelSwCallbacks(&B_003DD490, 1, tn, PMF_ARG(D_002A96E8, D_002A96E8.value), 0);
}
}
