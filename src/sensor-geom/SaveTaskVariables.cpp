// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "gamesave.h"
#include "job.h"
extern "C" int FTaskComplete(TASK *);
extern "C" void SaveJobVariables(JOB *);
/* Stores a task's counters, completion flag and state through the save paths the task has, then its job's. */
extern "C" void SaveTaskVariables(TASK *task)
{
    if (task->cause == 1)
        return;
    if (task->state == -1)
        return;
    s32 *pathEnter = task->pathEnter;
    if (pathEnter[0] != 0) {
        B_003D4A60.SetInt((SAVEPATH *)pathEnter, task->cEnter);
    }
    s32 *pathComplete = task->pathComplete;
    if (pathComplete[0] != 0) {
        B_003D4A60.SetInt((SAVEPATH *)pathComplete, task->cComplete);
    }
    s32 *pathSave = task->pathSave;
    if (pathSave[0] != 0) {
        B_003D4A60.SetBool((SAVEPATH *)pathSave, FTaskComplete(task) != 0);
    }
    s32 *pathState = task->pathState;
    if (pathState[0] != 0) {
        B_003D4A60.SetInt((SAVEPATH *)pathState, task->state);
    }
    s32 *pathForced = task->pathForced;
    if (pathForced[0] != 0) {
        B_003D4A60.SetBool((SAVEPATH *)pathForced, 0);
    }
    if (task->job != 0)
        SaveJobVariables(task->job);
}
