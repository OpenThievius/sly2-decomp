// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct JOB;
extern "C" void bevy_jobs_162df8(struct JOB *pjob);

extern "C" CRef RefCallRestartJob(BASIC *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    bevy_jobs_162df8((JOB *)object);
    return ref;
}
