// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "lo.h"
#include "refsplice.h"
extern "C" void func_00133380(LO *);

extern "C" CRef RefCallSendLoSpliceEvent6(LO *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    func_00133380(object);
    return refResult;
}
