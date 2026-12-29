/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "guard.h"

void FreeJumpAnim(void *pjumpanim);
void FreeDirAnim(void *pdiranims);

void ResetAnimref(struct ANIMREF *ref, struct STEPGUARD *pguard) {
    s32 kind = ref->kind;
    if (kind != 2) {
        if (kind == 3) {
            FreeDirAnim(ref->pdata);
            ref->pdata = 0;
        }
    } else {
        FreeJumpAnim(ref->pdata);
        ref->pdata = 0;
    }
    ref->oid = -1;
    ref->kind = -1;
}
