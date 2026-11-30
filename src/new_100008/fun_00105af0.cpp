// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void AddSwFocusFollower_thunk(BASIC *);

extern "C" CRef func_00105AF0(BASIC *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    AddSwFocusFollower_thunk(object);
    return refResult;
}

