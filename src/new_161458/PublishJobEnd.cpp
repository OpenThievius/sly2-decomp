// SPDX-License-Identifier: GPL-3.0-or-later
#include "job.h"

struct CAMERAFOLLOW;

extern "C" {
void SetTaskState(TASK *ptask, s32 state);
void StopJobIfCurrent(struct JOB *pjob);
struct SAVE;
void TryAutosave(SAVE *save, int force);
void bevy_camera_follow_activity(void *mgr, int event, void *arg);
extern CAMERAFOLLOW g_jobmgr;
extern SAVE g_save;

void PublishJobEnd(JOB *pjob) {
    if (pjob->field_0x78 == 0) {
        SetTaskState(pjob->ptaskEnd, 3);
    }
    bevy_camera_follow_activity(&g_jobmgr, 0x20, pjob);
    StopJobIfCurrent(pjob);
    if (pjob->field_0x78 == 0) {
        TryAutosave(&g_save, 0);
    }
}

}
