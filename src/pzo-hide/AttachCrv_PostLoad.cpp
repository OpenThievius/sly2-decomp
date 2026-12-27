// SPDX-License-Identifier: GPL-3.0-or-later
#include "pzo_hide.h"
#include "crv.h"

void PostLoLoad(LO *plo);
extern "C" {
void SetCameraZoneForcedState(s32, s32);
extern f32 RO_002BE8B4;

void AttachCrv_PostLoad(ATTACHCRV *attach) {
    PostLoLoad((LO *)attach);
    if (attach->member.field_0x0 != 0) {
        SetCameraZoneForcedState(attach->member.field_0x0, 0);
    }
    if (attach->radius == 1e10f) {
        attach->radius = SRadiusCrv((CRV *)attach) + RO_002BE8B4;
    }
}
}
