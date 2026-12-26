// SPDX-License-Identifier: GPL-3.0-or-later
#include "job.h"
#include "jobmgr.h"

extern "C" {
s32 FTaskRunning(TASK *);
s32 FJobRunning(JOB *);
extern "C" void bevy_camera_follow_activity(JOBMGR *, s32, LO *);
extern JOBMGR B_002DEB30;
}

void RefuseTaskState(TASK *task, s32 state) {
    s32 local;
    void *args[1];

    local = state;
    args[0] = &local;
    if (FTaskRunning(task)) {
        B_002DEB30.state = local;
        bevy_camera_follow_activity(&B_002DEB30, 0x27, task);
        task->HandleSpliceEvent(0x12, 0, 1, (sptr)args, 0);
    }
    JOB *job = task->job;
    if (job != 0 && FJobRunning(job)) {
        task->job->HandleSpliceEvent(0x12, 0, 1, (sptr)args, 0);
    }
}
