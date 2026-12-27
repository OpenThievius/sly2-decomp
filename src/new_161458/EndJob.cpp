/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "job.h"

extern "C" {
void LeaveTaskIfCurrent(struct TASK *task);
void SetTaskState(TASK *, int);
void StopJobIfCurrent(struct JOB *pjob);
void bevy_camera_follow_activity(void *mgr, int event, void *arg);
extern int B_002DEB30;
extern SW B_003DD490;
}

extern "C" void EndJob(JOB *pjob)
{
    ResetJob(pjob);
    SetTaskState(pjob->ptaskStart, 1);
    if (B_003DD490.ptaskCurrent != 0 && B_003DD490.ptaskCurrent->job == pjob) {
        LeaveTaskIfCurrent(B_003DD490.ptaskCurrent);
    }
    bevy_camera_follow_activity(&B_002DEB30, 0x1F, pjob);
    StopJobIfCurrent(pjob);
}
