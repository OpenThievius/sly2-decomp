// SPDX-License-Identifier: GPL-3.0-or-later
#include "guard.h"

extern "C" {
void ResetAnimref(ANIMREF *, STEPGUARD *);
void InitJumpAnim(struct JUMPANIM *pjumpanim);
JUMPANIM *PvAllocJumpAnim(u32);

void SetGuardAimJumpAnim(AIMSTATE *paim, s32 id, float, float, float, float) {
    ANIMREF *panimref = &paim->animref;
    ResetAnimref(panimref, paim->pguard);
    paim->animref.kind = 2;
    JUMPANIM *pjumpanim = PvAllocJumpAnim(sizeof(JUMPANIM));
    panimref->pdata = pjumpanim;
    InitJumpAnim(pjumpanim);
    ((JUMPANIM *)panimref->pdata)->field_0x0 = id;
    panimref->grf = 0;
}

}
