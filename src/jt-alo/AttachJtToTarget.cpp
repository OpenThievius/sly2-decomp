// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"
struct ATTACH;

extern "C" void StartAttach(ATTACH *pattach, unsigned kind, LO *ptarget, s32 imember);

extern "C" void AttachJtToTarget(JT *pjt, LO *plo) {
    if (plo != 0) {
        pjt->fAttachNoHold = 1;
        StartAttach((ATTACH *)pjt->PvAttach(), 6, plo, 0);
    } else if (pjt->attachKind == 6) {
        pjt->SetMode(0);
    }
}
