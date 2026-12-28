// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
extern "C" GUARDANIM *PguardanimFind(STEPGUARD *owner, u64 key)
{
    for (int index = 0; index < owner->canim; index++) {
        GUARDANIM *anim = &owner->aanim[index];
        if (anim->grf == key) return anim;
    }
    return 0;
}
