// SPDX-License-Identifier: GPL-3.0-or-later
#include "guard.h"

void BindAnimref(struct ANIMREF *panimref, struct STEPGUARD *pguard);
void SetGuardAimJumpAnim(struct AIMSTATE *paim, s32 id);

void SetGuardAimJumpAnimBind(struct AIMSTATE *paim, s32 id, float g0, float g1, float g2, float g3) {
    SetGuardAimJumpAnim(paim, id);
    BindAnimref(&paim->animref, paim->pguard);
}
