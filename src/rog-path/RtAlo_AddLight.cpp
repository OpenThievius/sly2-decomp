// SPDX-License-Identifier: GPL-3.0-or-later
#include "rtalo.h"
#include "light.h"
extern "C" {
/* gives the RTALO a light of its own, taken out of the world */
void RtAlo_AddLight(RTALO *prtalo, LIGHT *plight) {
    if (plight) {
        int ilight = prtalo->clight;
        prtalo->aplight[ilight] = plight;
        prtalo->clight = ilight + 1;
        plight->fDynamic = 1;
        plight->fExcludeDynamicObjects = 1;
        plight->Remove();
    }
}
}
