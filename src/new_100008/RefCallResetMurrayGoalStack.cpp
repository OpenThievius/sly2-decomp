// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "stepguard.h"
#include "refsplice.h"

extern "C" void ResetMurrayGoalStack(STEPGUARD *, int);

extern "C" CRef RefCallResetMurrayGoalStack(STEPGUARD *object, int count, CRef *args)
{
    int aotyp[1] = {0};
    int fResetGoalStack;
    RefSetArgsFromSplice(1, args, aotyp, &fResetGoalStack);
    CRef ref;
    ref.SetTag(TAGK_Void);
    ResetMurrayGoalStack(object, fResetGoalStack);
    return ref;
}
