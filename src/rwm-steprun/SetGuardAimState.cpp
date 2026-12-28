// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "stepguard.h"
#include "guard.h"
extern "C" void StartAnimref(ANIMREF *, STEPGUARD *, int, float);
extern "C" float GRandInRange(float, float);
extern "C" void SetGuardAim(STEPGUARD *, AIMSTATE *, int, QW);
extern "C" const float RO_FLT_002A88C4;
extern "C" void SetGuardAimState(STEPGUARD *pguard, AIMSTATE *paimstate, int lookFrom, QW vecLook) {
    if (pguard->paimstate) {
        StopAnimref(pguard->paimstate->panimref);
        AIMSTATE *paimstateOld = pguard->paimstate;
        float tNow = g_2dded0.t;
        float tCooldown = tNow + GRandInRange(paimstateOld->field_0x60, paimstateOld->field_0x64);
        pguard->paimstate = 0;
        pguard->tCooldown = tCooldown;
    }
    pguard->paimstate = paimstate;
    if (paimstate) {
        ANIMREF *panimref = paimstate->panimref;
        StartAnimref(panimref, pguard, panimref->grf | 1, 0.0f);
        pguard->tCooldown = RO_FLT_002A88C4;
    }
    SetGuardAim(pguard, paimstate, lookFrom, vecLook);
}
