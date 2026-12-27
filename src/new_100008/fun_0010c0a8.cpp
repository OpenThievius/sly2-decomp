// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "sw.h"
#include "refsplice.h"
extern "C" void func_002102A0(SW *);

extern "C" CRef func_0010C0A8(SW *sw, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_002102A0(sw);
    return ref;
}

