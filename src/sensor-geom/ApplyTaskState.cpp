#include "sw.h"
#include "clock.h"
#include "dl.h"
#include "job.h"
#include "jobmgr.h"
extern SW B_003DD490;
extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {
void ApplyTaskAnims(TASK *, int, int, ANIMREC *, int);
struct TASKTOGGLE;
extern "C" void ApplyTaskToggles(void *owner, int state, int count, TASKTOGGLE *toggles);
int FTaskRunning(TASK *);
void LeaveTaskIfCurrent(struct TASK *task);
extern "C" void bevy_camera_follow_activity(void *mgr, int event, void *arg);
extern JOBMGR B_002DEB30;
extern int B_002DEB44; // B_002DEB30.oidTask
void ApplyTaskState(TASK *task, int newState) {
    if (task->state != newState) {
        if (FTaskRunning(task) != 0) {
            bevy_camera_follow_activity(&B_002DEB30, 0x26, task);
            task->HandleSpliceEvent(TASKSE_StateChanging, 0, 0, 0, 0);
        }
        if (task->state == 1) RemoveDlEntry(&B_003DD490.dlTask, task);
        if (FTaskRunning(task) != 0) {
            ApplyTaskToggles(task, newState, task->ctoggle, task->atoggle);
            ApplyTaskAnims(task, newState, task->canim, task->aanim, task->cause);
        }
        switch (newState) {
        case 0:
            if (task->cause == 4) {
                JOB *job = task->job;
                task->cEnter = 0;
                task->cComplete = 0;
                if (job != 0) {
                    if (job->ptaskStart == task) job->count = 0;
                }
            }
            break;
        case 1:
            AppendDlEntry(&B_003DD490.dlTask, task);
            break;
        case 2:
            if (task->cause == 0) task->cComplete = task->cComplete + 1;
            break;
        }
        task->state = newState;
        task->tState = g_2dded0.t;
        SaveTaskVariables(task);
        if (FTaskRunning(task) != 0) {
            bevy_camera_follow_activity(&B_002DEB30, 0x25, task);
            task->HandleSpliceEvent(TASKSE_StateChanged, 0, 0, 0, 0);
            task->PostMessage(0x11, task);
        }
        unsigned cause = task->cause;
        switch (cause) {
        case 1:
            if (task->state == 1 && task->field_0x74 != 0) {
                B_002DEB44 = task->oid;
                return;
            }
            break;
        case 3:
            break;
        case 0:
        case 2:
        case 4:
            switch (task->state) {
            case 1:
                if (task->field_0x70 != 0) {
                    SwitchCurrentTask(task);
                    return;
                }
                break;
            case 0:
            case 3:
                LeaveTaskIfCurrent(task);
                break;
            }
            break;
        }
    }
}
}
