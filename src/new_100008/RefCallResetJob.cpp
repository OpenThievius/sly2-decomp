// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
#include "job.h"

extern "C" CRef RefCallResetJob(JOB *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef result;
    result.SetTag(TAGK_Void);
    ResetJob(object);
    return result;
}
