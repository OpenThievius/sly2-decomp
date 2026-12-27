// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
extern "C" {
s32 GrfsgsFromRef(s32);
GUARDANIM *PguardanimEnsure(STEPGUARD *, s64);
void func_0020BD78(JUMPANIM *);
JUMPANIM *func_0020C010(s32);

void func_00207D98(STEPGUARD *pguard, s32 refList, s32 oid) {
    GUARDANIM *panim = PguardanimEnsure(pguard, GrfsgsFromRef(refList));
    panim->ref.kind = 2;
    JUMPANIM *pjump = func_0020C010(sizeof(JUMPANIM));
    panim->ref.pdata = pjump;
    func_0020BD78(pjump);
    ((JUMPANIM *)panim->ref.pdata)->field_0x0 = oid; /* reloaded through the slot */
    panim->ref.grf = 0;
}

}
