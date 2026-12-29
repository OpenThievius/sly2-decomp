// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lo.h"
#include "grfentry.h"
#include "job.h"
struct WARP;
struct BOOTQ;
extern BOOTQ B_002E1E88;
extern "C" s32 FBootQueueHasEntries(struct BOOTQ *pbootq);
extern "C" void RunNextBootQueueEntry(BOOTQ *pbq);
extern "C" void RequestTaskState(void *, int, JOB *);
extern "C" void Warp_Start(WARP *pwarp);
void AdvanceAfterJobEnd(JOB *job)
{
    if (FBootQueueHasEntries(&B_002E1E88)) {
        RunNextBootQueueEntry(&B_002E1E88);
        return;
    }
    if (job->ptaskFollow) {
        RequestTaskState(job->ptaskFollow, 4, job);
        return;
    }
    LO *warp = job->ploWarpEnd;
    if (warp) {
        if (!(warp->grfSw & 1))
            warp->pgrfentry->grf |= 0x100;
        else
            warp->grfSw |= 0x100;
        Warp_Start((WARP *)job->ploWarpEnd);
    }
}
