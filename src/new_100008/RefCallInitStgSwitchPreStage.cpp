// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct STGSWITCH;
extern "C" void InitStgSwitchPreStage(STGSWITCH *);

extern "C" CRef RefCallInitStgSwitchPreStage(STGSWITCH *stgswitch, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    InitStgSwitchPreStage(stgswitch);
    return ref;
}
