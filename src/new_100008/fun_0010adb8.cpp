// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "jt.h"
#include "refsplice.h"
extern "C" int func_00142530(JT *);

extern "C" CRef func_0010ADB8(JT *object, int count, CRef *args)
{
    CRef refResult = RefSetArgsFromSplice(0, args, 0);
    refResult.SetBool(func_00142530(object) != 0);
    return refResult;
}

