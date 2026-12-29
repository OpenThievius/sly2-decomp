/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "job.h"
#include "jobmgr.h"

extern "C" {
void LeaveTaskIfCurrent(struct TASK *task);
void SetTaskState(TASK *, int);
void StopJobIfCurrent(struct JOB *pjob);
void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
extern JOBMGR g_jobmgr;
extern SW g_sw;
}

extern "C" void EndJob(JOB *pjob)
{
    ResetJob(pjob);
    SetTaskState(pjob->ptaskStart, 1);
    if (g_sw.ptaskCurrent != 0 && g_sw.ptaskCurrent->job == pjob) {
        LeaveTaskIfCurrent(g_sw.ptaskCurrent);
    }
    bevy_camera_follow_activity(&g_jobmgr, 0x1F, pjob);
    StopJobIfCurrent(pjob);
}
