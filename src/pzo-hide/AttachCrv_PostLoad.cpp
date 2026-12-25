// SPDX-License-Identifier: GPL-3.0-or-later
#include "pzo_hide.h"
#include "crv.h"

extern "C" {
void PostLoLoad();
f32 SRadiusCrv(CRV *);
void SetCameraZoneForcedState(s32, s32);
extern f32 RO_002BE8B4;

void AttachCrv_PostLoad(ATTACHCRV *attach) {
    PostLoLoad();
    s32 overrideTransform = attach->member.field_0x0;
    if (overrideTransform != 0) {
        SetCameraZoneForcedState(overrideTransform, 0);
    }
    if (attach->radius == 1e10f) {
        attach->radius = SRadiusCrv((CRV *)attach) + RO_002BE8B4;
    }
}
}
