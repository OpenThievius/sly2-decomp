/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
struct SLOTSO;
struct SO;

/* a SLOTSO override of SO slot 26: pso and pool pass straight through to SO_OnPoolClaim (slotso.h is C++ only, so pso stays opaque) */
struct SLOTSO;
struct SO;
void SO_OnPoolClaim(struct SO *so, void *pool);
void StartSlotSo(struct SLOTSO *pso);

void OnAddSlotSo(void *pso, void *pool) {
    SO_OnPoolClaim(pso, pool);
    StartSlotSo(pso);
}
