// SPDX-License-Identifier: GPL-3.0-or-later
#include "crv.h"
#include "pzo_hide.h"

extern "C" {
f32 SMaxCrv(struct CRV *crv);
f32 SMinCrv(struct CRV *crv);

s32 AttachCrv_FGetWrapRange(ATTACHCRV *attach, f32 *range)
{
    if (attach->closed) {
        range[0] = SMinCrv((CRV *)attach);
        range[1] = SMaxCrv((CRV *)attach);
        return 1;
    }
    return 0;
}
}
