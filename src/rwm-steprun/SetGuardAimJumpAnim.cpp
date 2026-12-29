// SPDX-License-Identifier: GPL-3.0-or-later
#include "guard.h"

extern "C" {
void ResetAnimref(struct ANIMREF *ref, struct STEPGUARD *pguard);
void InitJumpAnim(struct JUMPANIM *pjumpanim);
void *PvAllocJumpAnim(u32 cb);

void SetGuardAimJumpAnim(AIMSTATE *paim, s32 id, float, float, float, float) {
    ANIMREF *panimref = &paim->animref;
    ResetAnimref(panimref, paim->pguard);
    paim->animref.kind = 2;
    JUMPANIM *pjumpanim = (JUMPANIM *)PvAllocJumpAnim(sizeof(JUMPANIM));
    panimref->pdata = pjumpanim;
    InitJumpAnim(pjumpanim);
    ((JUMPANIM *)panimref->pdata)->field_0x0 = id;
    panimref->grf = 0;
}

}
