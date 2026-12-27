// SPDX-License-Identifier: GPL-3.0-or-later
#include "alloc.h"
#include "amb.h"

/* a sound effect: id -1 (none), a range and a volume */
struct SFX { s32 sfxid; f32 lmMin; f32 lmMax; f32 volume; u8 unknown_0x10[4]; };
extern "C" {
void *AllocateZeroedFrontMemory(ALLOCREQ *request);
SFX *NewSfx__FPP3SFX(void)
{
    ALLOCREQ req;
    req.cb = sizeof(SFX);
    req.cbAlign = 0x10;
    SFX *psfx = (SFX *)AllocateZeroedFrontMemory(&req);
    psfx->sfxid = -1;
    psfx->lmMin = AMB_DEFAULT_LM_MIN;
    psfx->lmMax = AMB_DEFAULT_LM_MAX;
    psfx->volume = 1.0f;
    return psfx;
}
}
