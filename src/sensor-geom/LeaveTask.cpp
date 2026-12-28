// SPDX-License-Identifier: GPL-3.0-or-later
#include "job.h"
#include "jobmgr.h"
#include "tasktoggle.h"
#include "hudlabel.h"
struct HUDLABEL;

struct SW;
struct HUD;
extern "C" {
extern SW g_sw;
extern JOBMGR g_jobmgr;
extern HUDLABEL g_hudlabel;
void SetSwCurrentTask(SW *, TASK *);
s32 FTaskRunning(TASK *);
extern "C" void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
extern "C" void ApplyTaskToggles(void *owner, int state, int count, TASKTOGGLE *toggles);
void ApplyTaskAnims(TASK *, s32, s32, ANIMREC *, s32);
void ClearHudLabel(HUDLABEL *phudlabel, s32 label);

void LeaveTask(TASK *task) {
    SetSwCurrentTask(&g_sw, 0);
    if (FTaskRunning(task)) {
        bevy_camera_follow_activity(&g_jobmgr, 0x24, task);
        ApplyTaskToggles(task, 5, task->ctoggle, task->atoggle);
        ApplyTaskAnims(task, 5, task->canim, task->aanim, task->cause);
        if (task->labelId != -1 && task->labelFlag != 0)
            ClearHudLabel(&g_hudlabel, task->labelId);
        task->HandleSpliceEvent(TASKSE_Leave, 0, 0, 0, 0);
    }
}
}
