// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BUTTON;
extern "C" void UntriggerButton(BUTTON *);

extern "C" CRef RefCallUntriggerButton(BUTTON *button, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    UntriggerButton(button);
    return ref;
}

