// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "lo.h"
#include "refsplice.h"
extern "C" void RtAlo_Show_thunk(LO *);

extern "C" CRef RefCallRtAloShow(LO *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    RtAlo_Show_thunk(object);
    return refResult;
}
