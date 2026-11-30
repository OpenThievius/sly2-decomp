// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct TASK;
extern "C" void SwitchCurrentTask(TASK *);

extern "C" CRef RefSwitchCurrentTask(TASK *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    SwitchCurrentTask(object);
    return refResult;
}
