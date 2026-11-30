// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "stepguard.h"
#include "refsplice.h"
extern "C" void ClearGuardClassFilters(STEPGUARD *);

extern "C" CRef func_00103A40(STEPGUARD *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    ClearGuardClassFilters(object);
    return refResult;
}

