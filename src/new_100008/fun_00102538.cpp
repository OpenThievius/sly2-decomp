// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct SNDSYSTEM;
extern "C" f32 MarkClockTickRealOnly__FP5CLOCK(SNDSYSTEM *psnd);

extern "C" CRef func_00102538(BASIC *object, int count, CRef *args)
{
    CRef ref = RefSetArgsFromSplice(0, args, 0);
    ref.SetF32(MarkClockTickRealOnly__FP5CLOCK((SNDSYSTEM *)object));
    return ref;
}
