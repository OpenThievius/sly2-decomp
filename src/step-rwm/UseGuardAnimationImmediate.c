/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "guardview.h"

void BindAnimref(struct ANIMREF *, struct STEPGUARDVIEW *);
s32 GrfsgsFromRef(void *);
struct GUARDANIM *PguardanimEnsure(struct STEPGUARDVIEW *guard, u64 key);
void UseGuardAnimation(struct STEPGUARDVIEW *, void *, void *, u32);

void UseGuardAnimationImmediate(struct STEPGUARDVIEW *pguard, void *refList, void *pdata, u32 grf) {
    struct GUARDANIM *panim;

    panim = PguardanimEnsure(pguard, GrfsgsFromRef(refList));
    UseGuardAnimation(pguard, refList, pdata, grf);
    BindAnimref(&panim->ref, pguard);
}
