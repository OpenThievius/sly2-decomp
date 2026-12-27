// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct ASEGA;
extern "C" void SnapAsega(ASEGA *, int);

extern "C" CRef RefCallSnapAsega(ASEGA *object, int count, CRef *args)
{
    int aotyp[1] = {0};
    int snap;
    RefSetArgsFromSplice(1, args, aotyp, &snap);
    CRef result;
    result.SetTag(TAGK_Void);
    SnapAsega(object, snap);
    return result;
}
