// SPDX-License-Identifier: GPL-3.0-or-later
#include "job.h"
#include "sw.h"
extern "C" {
extern SW B_003DD490;
int CploFindSwObjectsByClass(SW *, int, int, int, int, JOB **);
int FTaskComplete(TASK *);
void StopJobIfCurrent(struct JOB *pjob);
void SetCurrentJob(struct JOB *pjob);
#define JOB_SEARCH_MAX 256
// The current job is the last one found whose start task is complete and whose end task is not.
void UpdateCurrentJob()
{
    JOB *apjob[JOB_SEARCH_MAX];
    JOB *newJob = 0;
    int count = CploFindSwObjectsByClass(&B_003DD490, 5, CID_JOB, 0, JOB_SEARCH_MAX, apjob);
    for (int index = 0; index < count; index++) {
        JOB *job = apjob[index];
        if (FTaskComplete(job->ptaskStart) && !FTaskComplete(job->ptaskEnd))
            newJob = job;
    }
    if (newJob != B_003DD490.pjobCurrent) {
        if (B_003DD490.pjobCurrent != 0)
            StopJobIfCurrent(B_003DD490.pjobCurrent);
        if (newJob != 0)
            SetCurrentJob(newJob);
    }
}
}
