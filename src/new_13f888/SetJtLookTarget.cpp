/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jt.h"

void ReleaseJtLookHold(JT *pjt);

void SetJtLookTarget(JT *pjt, int kind, LO *plo) {
    if ((plo != pjt->ploLook) || (kind != pjt->kindLook)) {
        pjt->kindLook = kind;
        pjt->ploLook = plo;
        if (plo != 0 && pjt->tGlance != T_GLANCE_NONE) {
            pjt->fGlance = 1;
            ReleaseJtLookHold(pjt);
        }
    }
}
