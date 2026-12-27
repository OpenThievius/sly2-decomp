// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"

extern "C" {
void StartAttach(void *, s32, s32, s32);

void SetJtAttach5(JT *pjt, s32 ptarget) {
    if (ptarget != 0) {
        StartAttach(pjt->PvAttach(), 5, ptarget, 0);
        return;
    }
    if (pjt->attachKind != 5) {
        return;
    }
    pjt->SetMode(0);
}

}
