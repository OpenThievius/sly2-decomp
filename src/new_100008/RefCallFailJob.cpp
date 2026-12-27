// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JOB;
extern "C" void bevy_jobs_162dd0(JOB *);

extern "C" CRef RefCallFailJob(JOB *job, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    bevy_jobs_162dd0(job);
    return ref;
}
