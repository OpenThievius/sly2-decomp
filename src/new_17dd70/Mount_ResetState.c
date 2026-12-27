/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "mount.h"

s32 FIsPoSwFocus(struct PO *ppo);
void Mount_SetState(struct MOUNT *pmount, int newState);
void Mount_UpdateHealthBlot(struct MOUNT * self);
void func_0017F6B0(struct SOHIT *pso);

void Mount_ResetState(struct MOUNT *pmount) {
    func_0017F6B0(pmount);
    if (FIsPoSwFocus(pmount) != 0) {
        Mount_SetState(pmount, 1);
    } else {
        Mount_SetState(pmount, 0);
    }
    Mount_UpdateHealthBlot(pmount);
}
