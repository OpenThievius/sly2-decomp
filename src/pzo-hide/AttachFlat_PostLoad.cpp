// SPDX-License-Identifier: GPL-3.0-or-later
#include "pzo_hide.h"

extern "C" {
void PostLoLoad();
void SetCameraZoneForcedState(s32, s32);
extern f32 RO_002BE8C8;

void AttachFlat_PostLoad(ATTACHFLAT *attach) {
    PostLoLoad();
    s32 overrideTransform = attach->member.field_0x0;
    if (overrideTransform != 0) {
        SetCameraZoneForcedState(overrideTransform, 0);
    }
    if (attach->radius == 1e10f) {
        attach->radius = RO_002BE8C8;
    }
}
}
