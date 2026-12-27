// SPDX-License-Identifier: GPL-3.0-or-later
#include "job.h"
#include "jobmgr.h"
#include "tasktoggle.h"

struct SW;
struct HUD;
extern "C" {
extern SW B_003DD490;
extern JOBMGR B_002DEB30;
extern HUD B_003DA0C0;
void SetSwCurrentTask(SW *, TASK *);
s32 FTaskRunning(TASK *);
extern "C" void bevy_camera_follow_activity(void *mgr, int event, void *arg);
extern "C" void ApplyTaskToggles(void *owner, int state, int count, TASKTOGGLE *toggles);
void ApplyTaskAnims(TASK *, s32, s32, ANIMREC *, s32);
void ClearHudLabel(HUD *, s32);

void LeaveTask(TASK *task) {
    SetSwCurrentTask(&B_003DD490, 0);
    if (FTaskRunning(task)) {
        bevy_camera_follow_activity(&B_002DEB30, 0x24, task);
        ApplyTaskToggles(task, 5, task->ctoggle, task->atoggle);
        ApplyTaskAnims(task, 5, task->canim, task->aanim, task->cause);
        if (task->labelId != -1 && task->labelFlag != 0)
            ClearHudLabel(&B_003DA0C0, task->labelId);
        task->HandleSpliceEvent(TASKSE_Leave, 0, 0, 0, 0);
    }
}
}
