// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "stepguard.h"
#include "guard.h"
extern "C" void StopAnimref(ANIMREF *);
extern "C" void StartAnimref(ANIMREF *, STEPGUARD *, int, float);
extern "C" float GRandInRange(float, float);
extern "C" void func_0020AC28(STEPGUARD *, AIMSTATE *, int, QW);
extern "C" const float RO_FLT_002A88C4;
void func_0020AB68(STEPGUARD *pguard, AIMSTATE *paimstate, int lookFrom, QW vecLook) {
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
    func_0020AC28(pguard, paimstate, lookFrom, vecLook);
}
