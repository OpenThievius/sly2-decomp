// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BUTTON;
extern "C" void TriggerButton(BUTTON *);

extern "C" CRef RefCallTriggerButton(BUTTON *button, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    TriggerButton(button);
    return ref;
}

