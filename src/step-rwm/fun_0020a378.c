/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "guardview.h"

int FIsBasicDerivedFrom(struct BASIC *pbasic, int cidBase);
int func_0020A298(struct STEPGUARDVIEW *pguard, struct LO *plo, u64 grfsgs);
extern struct STEPGUARDVIEW *B_002DD648;

s32 func_0020A378(struct STEPGUARDVIEW *pguard, struct LO *plo, u64 grfsgs) {
    if ((FIsBasicDerivedFrom((struct BASIC *)plo, 0x36) != 0) && (FIsBasicDerivedFrom((struct BASIC *)pguard, 0x3A) == 0) && (FIsBasicDerivedFrom((struct BASIC *)pguard, 0x3D) == 0) && (pguard != B_002DD648)) {
        return 1;
    }
    return func_0020A298(pguard, plo, grfsgs);
}
