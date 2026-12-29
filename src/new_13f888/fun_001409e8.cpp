// SPDX-License-Identifier: GPL-3.0-or-later
#include "dl.h"
#include "sly2.h"
#include "jt.h"
#include "stepguard.h"
#include "hitfx.h"
#include "hitfxsensor.h"
#ifndef __mips__
#include "sw.h"
extern SW g_sw;
#endif
extern "C" {
s32 bevy_player_p15_binoc_active(JT *pjt);
struct LO;
s128 PosLoWorld(LO *plo);
HITFX *PhitfxSpawn(HITFXDEF *pdef, QW pos, LO *ploTarget);
s32 FIsGuardInSgs(struct STEPGUARD *pguard, s32 sgs);
int FHitFxSensorReaches(HITFXSENSOR *psensor, HITFX *phitfx);
void HitFx_Remove(HITFX *phitfx);
}
#ifdef __mips__
extern "C" STEPGUARD *g_sw_dlStepguard;
#else
#define g_sw_dlStepguard (*(STEPGUARD * *)&g_sw.dlStepguard)
#endif
#ifdef __mips__
extern HITFXSENSOR *g_sw_dlHitfxsensor;
#else
#define g_sw_dlHitfxsensor (*(HITFXSENSOR * *)&g_sw.dlHitfxsensor)
#endif
extern "C" int func_001409E8(JT *jt)
{
    CListWalk walk(&g_sw_dlStepguard);
    if (bevy_player_p15_binoc_active(jt))
        return 2;
    HITFX *phitfx = 0;
    if (jt->hitfxParms) {
        QW pos = PosLoWorld(jt);
        phitfx = PhitfxSpawn((HITFXDEF *)jt->hitfxParms, pos, jt);
    }
    if (!phitfx)
        return 2;
    int result = 0;
    for (STEPGUARD *guard = g_sw_dlStepguard; guard; guard = guard->pnext) {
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
        for (HITFXSENSOR *sensor = g_sw_dlHitfxsensor; sensor; sensor = (HITFXSENSOR *)sensor->dle.next) {
            if (FHitFxSensorReaches(sensor, phitfx)) {
                result = 1;
                break;
            }
        }
    }
    HitFx_Remove(phitfx);
    return result;
}
