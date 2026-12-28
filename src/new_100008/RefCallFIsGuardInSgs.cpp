// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "stepguard.h"
#include "refsplice.h"
extern "C" int FIsGuardInSgs(STEPGUARD *, int);

extern "C" CRef RefCallFIsGuardInSgs(STEPGUARD *guard, int count, CRef *args)
{
    int aotyp[1] = {0x1010};
    int sgs;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &sgs);
    ref.SetBool(FIsGuardInSgs(guard, sgs) != 0);
    return ref;
}

