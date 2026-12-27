// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "brk.h"
#include "refsplice.h"
extern "C" void func_002289B0(BRK *);

extern "C" CRef func_0010B8F8(BRK *brk, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_002289B0(brk);
    return ref;
}

