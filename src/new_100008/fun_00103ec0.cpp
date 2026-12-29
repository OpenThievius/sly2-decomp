// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct STEPGUARD;
extern "C" int FGuardScriptRunning(STEPGUARD *, BASIC *);

extern "C" CRef func_00103EC0(STEPGUARD *guard, int count, CRef *args)
{
    int aotyp[1] = {0x2071};
    BASIC *commandArgument;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &commandArgument);
    ref.SetBool(FGuardScriptRunning(guard, commandArgument) != 0);
    return ref;
}

