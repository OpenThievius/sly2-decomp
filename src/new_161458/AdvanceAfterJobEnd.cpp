// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lo.h"
#include "grfentry.h"
struct JOB { u8 unknown_0x0[0xC0]; void *task; int pad2[2]; LO *warp; };
struct BQ;
extern BQ B_002E1E88;
extern "C" int FBootQueueHasEntries(BQ *);
extern "C" void RunNextBootQueueEntry(BQ *);
extern "C" void RequestTaskState(void *, int, JOB *);
extern "C" void Warp_Start(LO *);
void AdvanceAfterJobEnd(JOB *job)
{
    if (FBootQueueHasEntries(&B_002E1E88)) {
        RunNextBootQueueEntry(&B_002E1E88);
        return;
    }
    if (job->task) {
        RequestTaskState(job->task, 4, job);
        return;
    }
    LO *warp = job->warp;
    if (warp) {
        unsigned flags = warp->grfSw;
        if (!(flags & 1))
            warp->pgrfentry->grf |= 0x100;
        else
            warp->grfSw = flags | 0x100;
        Warp_Start(job->warp);
    }
}
