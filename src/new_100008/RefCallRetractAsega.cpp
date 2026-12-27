// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct ASEGA;
extern "C" void RetractAsega(ASEGA *);

extern "C" CRef RefCallRetractAsega(ASEGA *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef result;
    result.SetTag(TAGK_Void);
    RetractAsega(object);
    return result;
}
