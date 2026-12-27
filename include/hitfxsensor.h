/* SPDX-License-Identifier: GPL-3.0-or-later */
/* HITFXSENSOR, the hit-effect sensor: an LO (InitHitFxSensor starts it with InitXfm) that keeps up to eight hit effects it has seen
   and sits in the list SW::dlHitfxsensor, which func_001409E8 walks. C++ only. */
#ifndef SLY2_HITFXSENSOR_H
#define SLY2_HITFXSENSOR_H
#include "lo.h"
#include "dl.h"
struct HITFX;
struct HITFXSENSOR : LO {
    u8 unknown_0x50[0x90];
    /* 0xE0 */ s32 chitfx;               /* SweepHitFxSensor, UpdateHitFxSensor: how many hit effects it holds */
    /* 0xE4 */ struct HITFX *aphitfx[8]; /* the same */
    /* 0x104 */ DLE dle;                 /* its link in SW::dlHitfxsensor (InitDl ibDle 0x104) */
};
#if defined(__mips__)
SLY2_OFFSET_CHECK(HITFXSENSOR, dle, 0x104);
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
int FHitFxSensorReaches(HITFXSENSOR *psensor, HITFX *phitfx);
}
#endif

#endif
