// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct VOLBTN;
extern "C" void UntriggerVolbtn(VOLBTN *pvolbtn);

extern "C" CRef RefCallUntriggerVolbtn(BASIC *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    UntriggerVolbtn((VOLBTN *)object);
    return ref;
}

