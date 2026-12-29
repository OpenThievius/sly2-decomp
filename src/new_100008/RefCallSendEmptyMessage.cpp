// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct EXPL;
extern "C" void SendEmptyMessage(EXPL *target);

extern "C" CRef RefCallSendEmptyMessage(BASIC *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SendEmptyMessage((EXPL *)object);
    return ref;
}

