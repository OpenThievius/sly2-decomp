// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "gamesave.h"
#include "job.h"
extern "C" int FTaskComplete(TASK *);
/* Stores a task's counters, completion flag and state through the save paths the task has, then its job's. */
extern "C" void SaveTaskVariables(TASK *task)
{
    if (task->cause == 1)
        return;
    if (task->state == -1)
        return;
    SAVEPATH *pathEnter = &task->pathEnter;
    if (pathEnter->csym != 0) {
        g_savedata.SetInt(pathEnter, task->cEnter);
    }
    SAVEPATH *pathComplete = &task->pathComplete;
    if (pathComplete->csym != 0) {
        g_savedata.SetInt(pathComplete, task->cComplete);
    }
    SAVEPATH *pathSave = &task->pathSave;
    if (pathSave->csym != 0) {
        g_savedata.SetBool(pathSave, FTaskComplete(task) != 0);
    }
    SAVEPATH *pathState = &task->pathState;
    if (pathState->csym != 0) {
        g_savedata.SetInt(pathState, task->state);
    }
    SAVEPATH *pathForced = &task->pathForced;
    if (pathForced->csym != 0) {
        g_savedata.SetBool(pathForced, 0);
    }
    if (task->job != 0)
        SaveJobVariables(task->job);
}
