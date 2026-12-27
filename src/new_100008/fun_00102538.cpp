// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

extern "C" float MarkClockTickRealOnly__FP5CLOCK(BASIC *);

extern "C" CRef func_00102538(BASIC *object, int count, CRef *args)
{
    CRef result = RefSetArgsFromSplice(0, args, 0);
    result.SetF32(MarkClockTickRealOnly__FP5CLOCK(object));
    return result;
}
