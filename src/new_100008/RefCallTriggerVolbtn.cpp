// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct VOLBTN;
extern "C" void TriggerVolbtn(VOLBTN *pvolbtn);

extern "C" CRef RefCallTriggerVolbtn(BASIC *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    TriggerVolbtn((VOLBTN *)object);
    return ref;
}

