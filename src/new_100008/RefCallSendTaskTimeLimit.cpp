// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
#include "job.h"

extern "C" CRef RefCallSendTaskTimeLimit(TASK *object, int count, CRef *args)
{
    int aotyp[1] = {0};
    int timeLimit;
    RefSetArgsFromSplice(1, args, aotyp, &timeLimit);
    CRef result;
    result.SetTag(TAGK_Void);
    SendTaskTimeLimit(object, timeLimit);
    return result;
}
