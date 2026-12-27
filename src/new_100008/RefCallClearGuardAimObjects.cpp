// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "stepguard.h"
#include "refsplice.h"
struct STEPGUARD;
extern "C" void ClearGuardAimObjects(STEPGUARD *);

extern "C" CRef RefCallClearGuardAimObjects(STEPGUARD *pguard, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    ClearGuardAimObjects(pguard);
    return ref;
}

