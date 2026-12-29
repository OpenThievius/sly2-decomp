// SPDX-License-Identifier: GPL-3.0-or-later
#include "dl.h"
#include "sw.h"
#include "sly2.h"
#include "hitfx.h"
#include "stepguard.h"
#include "clock.h"
extern SW g_sw;
extern "C" {
int NCompareHitfxForGuard(STEPGUARD *, HITFX *, HITFX *);
SENSORENTRY *PentryFindSensorLo(SENSOR *, LO *);
void SetSensorEntryState(SENSOR *, SENSORENTRY *, int);
extern float g_dtGuardHitfxCooldown;
}
extern "C" HITFX *PhitfxChooseForGuard(STEPGUARD *pguard, HITFX *phitfxCurrent)
{
    CListWalk walk(&g_sw.dlHitfx);
    if (FIsGuardSensing(pguard) == 0)
        return phitfxCurrent;
    HITFX *pbest = phitfxCurrent;
    for (HITFX *phitfx = (HITFX *)g_sw.dlHitfx.head; phitfx != 0; phitfx = phitfx->pnext) {
        if (pguard->Slot89(phitfx) != 0) {
            if (pbest == 0 || NCompareHitfxForGuard(pguard, phitfx, pbest) < 0)
                pbest = phitfx;
        }
    }
    if (pbest != 0 && pbest->level == 4) {
        SENSORENTRY *pentry = PentryFindSensorLo(pguard->psensor, pbest->source);
        if (pentry != 0) {
            if (pentry->state == 0) {
                SetSensorEntryState(pguard->psensor, pentry, 2);
                pguard->tCooldown = g_2dded0.t + g_dtGuardHitfxCooldown;
            }
            return phitfxCurrent;
        }
    }
    return pbest;
}
