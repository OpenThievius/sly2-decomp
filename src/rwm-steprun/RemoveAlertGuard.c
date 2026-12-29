// SPDX-License-Identifier: GPL-3.0-or-later
#include "guard.h"

void CopyAb__FPvT0Ui(void *pvDest, void *pvSource, u32 cb);
int IndexOfAlertGuard(struct ALERT *owner, struct STEPGUARD *guard);

void RemoveAlertGuard(struct ALERT *palert, struct STEPGUARD *pguard) {
    s32 index;
    s32 cguardNew;
    s32 cMoved;
    struct STEPGUARD **ppguard;

    index = IndexOfAlertGuard(palert, pguard);
    cguardNew = palert->cguard - 1;
    ppguard = &palert->apguard[index];
    cMoved = cguardNew - index;
    palert->cguard = cguardNew;
    CopyAb__FPvT0Ui(ppguard, ppguard + 1, cMoved * 4);
}
