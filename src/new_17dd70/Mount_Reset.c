/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "mount.h"
struct MOUNT;

void Mount_SetState(struct MOUNT *pmount, int newState);
void SoHit_RemoveLoHierarchy(struct SOHITVIEW *pso);

void Mount_Reset(struct MOUNT *pmount) {
    SoHit_RemoveLoHierarchy(pmount);
    Mount_SetState(pmount, -1);
}
