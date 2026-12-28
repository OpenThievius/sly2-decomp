// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"

extern "C" void StartAttach(void *, int, LO *, int);

extern "C" void AttachJtToTarget(JT *pjt, LO *plo) {
    if (plo != 0) {
        pjt->fAttachNoHold = 1;
        StartAttach(pjt->PvAttach(), 6, plo, 0);
    } else if (pjt->attachKind == 6) {
        pjt->SetMode(0);
    }
}
