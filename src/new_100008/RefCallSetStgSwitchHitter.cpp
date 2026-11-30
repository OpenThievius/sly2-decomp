// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct STGSWITCH;
extern "C" void SetStgSwitchHitter(STGSWITCH *, int, int);

extern "C" CRef RefCallSetStgSwitchHitter(STGSWITCH *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    SetStgSwitchHitter(object, 0, 0);
    return refResult;
}
