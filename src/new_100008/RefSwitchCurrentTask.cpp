// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
#include "job.h"

extern "C" CRef RefSwitchCurrentTask(TASK *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef result;
    result.SetTag(TAGK_Void);
    SwitchCurrentTask(object);
    return result;
}
