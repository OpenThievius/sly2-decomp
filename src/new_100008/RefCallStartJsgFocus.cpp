// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct JSG;
extern "C" void StartJsgFocus(JSG *);

extern "C" CRef RefCallStartJsgFocus(JSG *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef result;
    result.SetTag(TAGK_Void);
    StartJsgFocus(object);
    return result;
}
