// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "gamesave.h"
#include "job.h"
extern "C" s32 FEndTaskComplete(struct JOB *pjob);
/* Stores a job's start count, its completion flag and its running time through the save paths the job has. */
extern "C" void SaveJobVariables(JOB *job)
{
    s32 *pathStart = job->pathStart;
    if (pathStart[0] != 0) {
        g_savedata.SetInt((SAVEPATH *)pathStart, job->count);
    }
    s32 *pathComplete = job->pathComplete;
    if (pathComplete[0] != 0) {
        g_savedata.SetBool((SAVEPATH *)pathComplete, FEndTaskComplete(job) != 0);
    }
    s32 *pathTime = job->pathTime;
    if (pathTime[0] != 0) {
        g_savedata.SetFloat((SAVEPATH *)pathTime, job->tJob);
    }
}
