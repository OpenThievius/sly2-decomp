// SPDX-License-Identifier: GPL-3.0-or-later
#include "job.h"
#include "jobmgr.h"

extern "C" {
s32 FTaskRunning(TASK *);
s32 FJobRunning(JOB *);
extern "C" void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
extern JOBMGR g_jobmgr;
}

extern "C" void RefuseTaskState(TASK *task, s32 state) {
    void *args[1];

    s32 refused = state;
    args[0] = &refused;
    if (FTaskRunning(task)) {
        g_jobmgr.state = refused;
        bevy_camera_follow_activity(&g_jobmgr, 0x27, task);
        task->HandleSpliceEvent(TASKSE_Refused, 0, 1, (sptr)args, 0);
    }
    JOB *job = task->job;
    if (job != 0 && FJobRunning(job)) {
        task->job->HandleSpliceEvent(TASKSE_Refused, 0, 1, (sptr)args, 0);
    }
}
