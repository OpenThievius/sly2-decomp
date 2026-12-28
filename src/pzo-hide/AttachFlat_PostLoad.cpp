// SPDX-License-Identifier: GPL-3.0-or-later
#include "pzo_hide.h"

struct TN;
extern "C" void PostLoLoad(LO *plo);
extern "C" {
void SetCameraZoneForcedState(TN *, int);
extern f32 RO_002BE8C8;

void AttachFlat_PostLoad(ATTACHFLAT *attach) {
    PostLoLoad((LO *)attach);
    if (attach->member.field_0x0 != 0) {
        SetCameraZoneForcedState((TN *)attach->member.field_0x0, 0);
    }
    if (attach->radius == 1e10f) {
        attach->radius = RO_002BE8C8;
    }
}
}
