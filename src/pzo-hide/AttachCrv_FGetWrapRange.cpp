// SPDX-License-Identifier: GPL-3.0-or-later
#include "pzo_hide.h"

extern "C" {
f32 SMaxCrv(void *);
f32 SMinCrv(void *);

s32 AttachCrv_FGetWrapRange(ATTACHCRV *attach, f32 *range)
{
    if (attach->closed) {
        range[0] = SMinCrv(attach);
        range[1] = SMaxCrv(attach);
        return 1;
    }
    return 0;
}
}
