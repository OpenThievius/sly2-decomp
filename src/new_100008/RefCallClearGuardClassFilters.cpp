// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "stepguard.h"
#include "refsplice.h"
extern "C" void ClearGuardClassFilters(STEPGUARD *);

extern "C" CRef RefCallClearGuardClassFilters(STEPGUARD *guard, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    ClearGuardClassFilters(guard);
    return ref;
}

