// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "warp.h"
#include "refsplice.h"
extern "C" void Warp_Start(WARP *);

extern "C" CRef RefWarpStart(WARP *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    Warp_Start(object);
    return refResult;
}
