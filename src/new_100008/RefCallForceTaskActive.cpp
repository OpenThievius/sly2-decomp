// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct TASK;
extern "C" void ForceTaskActive(TASK *);

extern "C" CRef RefCallForceTaskActive(TASK *task, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    ForceTaskActive(task);
    return ref;
}

