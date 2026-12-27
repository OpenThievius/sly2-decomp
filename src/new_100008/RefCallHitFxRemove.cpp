// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct HITFX;
extern "C" void HitFx_Remove(HITFX *);

extern "C" CRef RefCallHitFxRemove(HITFX *pfx, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    HitFx_Remove(pfx);
    return ref;
}

