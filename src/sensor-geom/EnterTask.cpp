// SPDX-License-Identifier: GPL-3.0-or-later
#include "job.h"
#include "jobmgr.h"
#include "sw.h"
#include "tasktoggle.h"
#include "hudlabel.h"
struct HUDLABEL;

struct HUD;
extern "C" {
extern SW g_sw;
extern JOBMGR g_jobmgr;
extern HUDLABEL g_hudlabel;
void SetSwCurrentTask(SW *, TASK *);
void SetSwRestartTask(SW *, TASK *);
s32 FIsCurrentJob(struct JOB *p);
void ActivateJobOfTask(struct JOB *pjob);
s32 FTaskRunning(TASK *);
extern "C" void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
extern "C" void ApplyTaskToggles(void *owner, int state, int count, TASKTOGGLE *toggles);
void ApplyTaskAnims(TASK *, s32, s32, ANIMREC *, s32);
void ShowHudLabel(HUDLABEL *phudlabel, s32 label, f32 tHold);
void Warp_Start(WARP *pwarp);
}

void EnterTask(TASK *task) {
    SetSwCurrentTask(&g_sw, task);
    if (task->oidSpawn != -1)
        SetSwRestartTask(&g_sw, task);
    if (task->job != 0 && !FIsCurrentJob(task->job))
        ActivateJobOfTask(task->job);
    if (!FTaskRunning(task))
        return;
    task->cEnter += 1;
    SaveTaskVariables(task);
    bevy_camera_follow_activity(&g_jobmgr, 0x23, task);
    ApplyTaskToggles(task, 4, task->ctoggle, task->atoggle);
    ApplyTaskAnims(task, 4, task->canim, task->aanim, task->cause);
    if (task->labelId != -1 && task->labelFlag != 0)
        ShowHudLabel(&g_hudlabel, task->labelId, -1.0f);
    task->HandleSpliceEvent(TASKSE_Enter, 0, 0, 0, 0);
    if (task->plo != 0) {
        if (!(task->plo->grfSw & 1))
            task->plo->pgrfentry->grf |= 0x100;
        else
            task->plo->grfSw |= 0x100;
        Warp_Start((WARP *)task->plo);
    }
}
