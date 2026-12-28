// SPDX-License-Identifier: GPL-3.0-or-later
#include "jtzap.h"
struct JMP;
extern "C" {
void SetJmpState(JMP *pjmp, int kind, int param, void *pvBody);
void SetJtZapState(JTZAP *, s32);
void WarpZapToSafePoint(struct JT **ppjt);

void ZapFinishFallRecovery(JTZAP *pzap) {
    if (*pzap->phealth > 0) {
        SO *ptarget = pzap->ptarget;
        if (ptarget != 0 && (ptarget->grfso & (1UL << 33))) {
            WarpZapToSafePoint(&pzap->pjt);
        } else {
            SetJmpState((JMP *)pzap->pjt->PvJmp(), 0xB, 0, 0);
        }
        return;
    }
    SetJtZapState(pzap, 8);
}
}
