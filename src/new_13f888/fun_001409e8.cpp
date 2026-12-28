// SPDX-License-Identifier: GPL-3.0-or-later
#include "dl.h"
#include "sly2.h"
#include "jt.h"
#include "stepguard.h"
#include "hitfx.h"
#include "hitfxsensor.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
extern "C" {
s32 bevy_player_p15_binoc_active(JT *pjt);
struct LO;
s128 PosLoWorld(LO *plo);
HITFX *PhitfxSpawn(void *, QW, void *);
int FIsGuardInSgs(void *, int);
int FHitFxSensorReaches(HITFXSENSOR *psensor, HITFX *phitfx);
void HitFx_Remove(HITFX *phitfx);
}
#ifdef __mips__
extern "C" STEPGUARD *B_003E1444;
#else
#define B_003E1444 (*(STEPGUARD * *)&B_003DD490.dlStepguard)
#endif
#ifdef __mips__
extern HITFXSENSOR *B_003E1468;
#else
#define B_003E1468 (*(HITFXSENSOR * *)&B_003DD490.dlHitfxsensor)
#endif
extern "C" int func_001409E8(JT *jt)
{
    CListWalk walk(&B_003E1444);
    if (bevy_player_p15_binoc_active(jt))
        return 2;
    HITFX *phitfx = 0;
    if (jt->hitfxParms) {
        QW pos = PosLoWorld(jt);
        phitfx = PhitfxSpawn(jt->hitfxParms, pos, jt);
    }
    if (!phitfx)
        return 2;
    int result = 0;
    for (STEPGUARD *guard = B_003E1444; guard; guard = guard->pnext) {
        if (FIsGuardInSgs(guard, 0x1D) || FIsGuardInSgs(guard, 0xB)) {
            result = 2;
            break;
        }
        if (guard->Slot89(phitfx)) {
            result = 1;
            break;
        }
    }
    if (!result) {
        for (HITFXSENSOR *sensor = B_003E1468; sensor; sensor = (HITFXSENSOR *)sensor->dle.next) {
            if (FHitFxSensorReaches(sensor, phitfx)) {
                result = 1;
                break;
            }
        }
    }
    HitFx_Remove(phitfx);
    return result;
}
