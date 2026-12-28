// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
extern "C" {
s32 GrfsgsFromRef(void *refList);
struct GUARDANIM;
GUARDANIM *PguardanimEnsure(STEPGUARD *guard, u64 key);
struct JUMPANIM;
void InitJumpAnim(struct JUMPANIM *pjumpanim);
void *PvAllocJumpAnim(u32 cb);

void UseGuardJumpAnimation(STEPGUARD *pguard, void *refList, s32 oid, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    GUARDANIM *panim = PguardanimEnsure(pguard, GrfsgsFromRef(refList));
    panim->ref.kind = 2;
    JUMPANIM *pjump = (JUMPANIM *)PvAllocJumpAnim(sizeof(JUMPANIM));
    panim->ref.pdata = pjump;
    InitJumpAnim(pjump);
    ((JUMPANIM *)panim->ref.pdata)->field_0x0 = oid; /* reloaded through the slot */
    panim->ref.grf = 0;
}

}
