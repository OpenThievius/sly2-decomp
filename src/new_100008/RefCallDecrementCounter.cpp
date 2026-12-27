// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct SNDSYSTEM;
extern "C" void func_001FEEA0(SNDSYSTEM *);

extern "C" CRef RefCallDecrementCounter(SNDSYSTEM *psnd, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001FEEA0(psnd);
    return ref;
}

