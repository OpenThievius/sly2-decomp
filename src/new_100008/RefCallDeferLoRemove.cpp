// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct LO;
extern "C" void DeferLoRemove(LO *plo);

extern "C" CRef RefCallDeferLoRemove(BASIC *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    DeferLoRemove((LO *)object);
    return ref;
}

