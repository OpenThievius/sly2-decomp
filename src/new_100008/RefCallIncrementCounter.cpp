// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct SNDSYSTEM;
extern "C" void func_001FEE90(SNDSYSTEM *);

extern "C" CRef RefCallIncrementCounter(SNDSYSTEM *psnd, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001FEE90(psnd);
    return ref;
}
