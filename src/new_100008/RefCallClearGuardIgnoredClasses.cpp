// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "stepguard.h"
#include "refsplice.h"

extern "C" void ClearGuardIgnoredClasses(STEPGUARD *);

extern "C" CRef RefCallClearGuardIgnoredClasses(STEPGUARD *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    ClearGuardIgnoredClasses(object);
    return ref;
}
