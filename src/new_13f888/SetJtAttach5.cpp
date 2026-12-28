// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"
#include "attach.h"

struct LO;

extern "C" {
void StartAttach(ATTACH *pattach, unsigned kind, LO *ptarget, s32 imember);

void SetJtAttach5(JT *pjt, LO *ptarget) {
    if (ptarget != 0) {
        StartAttach((ATTACH *)pjt->PvAttach(), 5, ptarget, 0);
        return;
    }
    if (pjt->attachKind != 5) {
        return;
    }
    pjt->SetMode(0);
}

}
