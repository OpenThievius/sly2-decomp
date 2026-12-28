// SPDX-License-Identifier: GPL-3.0-or-later
#include "rtalo.h"
extern "C" {
void RenderGlobsetRtalo(GLOBSET *pglobset, RTALO *prtalo);

void RtAlo_RenderGlobsets(RTALO *prtalo) {
    if (prtalo->pwindow != 0) {
        for (s32 ipso = 0; ipso < prtalo->count; ipso++) {
            RenderGlobsetRtalo(&prtalo->apso[ipso]->globset, prtalo);
        }
    }
}

}
