// SPDX-License-Identifier: GPL-3.0-or-later
#include "guardview.h"
#include "joy.h"

float RadYawSo(struct SOVIEW *pso);
void RotateSoToMat();                               /* extern */
void SetStepRadTarget(struct STEP *pstep, float rad);

void RotateStepToMat(struct STEPVIEW *pstep) {
    struct JOY *pjoy;

    RotateSoToMat();
    SetStepRadTarget(pstep, RadYawSo(pstep));
    pjoy = pstep->pjoy;
    if (pjoy != 0) {
        pjoy->radStick = pstep->radHeading;
    }
}
