// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
extern "C" {
s32 GrfsgsFromRef(void *refList);
struct GUARDANIM;
GUARDANIM *PguardanimEnsure(STEPGUARD *guard, u64 key);
struct JUMPANIM;
void func_0020BD78(struct JUMPANIM *pjumpanim);
JUMPANIM *func_0020C010(u32 cb);

void func_00207D98(STEPGUARD *pguard, void *refList, s32 oid, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    GUARDANIM *panim = PguardanimEnsure(pguard, GrfsgsFromRef(refList));
    panim->ref.kind = 2;
    JUMPANIM *pjump = func_0020C010(sizeof(JUMPANIM));
    panim->ref.pdata = pjump;
    func_0020BD78(pjump);
    ((JUMPANIM *)panim->ref.pdata)->field_0x0 = oid; /* reloaded through the slot */
    panim->ref.grf = 0;
}

}
