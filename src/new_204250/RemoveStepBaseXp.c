/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "guardview.h"
#include "soview.h"

void func_001F5988(struct SO *pso, void *psoOther);

void RemoveStepBaseXp(struct STEPVIEW *pstep, struct SO *psoDiscarded) {
    struct SOVIEW *psoSurface;

    func_001F5988(pstep, psoDiscarded);
    psoSurface = (struct SOVIEW *)pstep->psoSurface;
    if ((psoSurface != 0) && (psoSurface->field_0x48 == psoDiscarded)) {
        pstep->psoSurface = 0;
    }
}
