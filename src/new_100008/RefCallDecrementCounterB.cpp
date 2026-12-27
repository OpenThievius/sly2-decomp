// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct SNDSYSTEM;
extern "C" void DecrementCounterB_1feec0(SNDSYSTEM *);

extern "C" CRef RefCallDecrementCounterB(SNDSYSTEM *psnd, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    DecrementCounterB_1feec0(psnd);
    return ref;
}

