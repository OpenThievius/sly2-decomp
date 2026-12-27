// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct TASK;
extern "C" void func_00164AA8(TASK *);

extern "C" CRef RefCallForceTaskLocked(TASK *task, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_00164AA8(task);
    return ref;
}
