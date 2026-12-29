// SPDX-License-Identifier: GPL-3.0-or-later
#include "job.h"
#include "sw.h"
extern "C" {
extern SW g_sw;
int CploFindSwObjectsByClass(SW *psw, int grffso, int cid, LO *ploContext, int cploMax, LO **aplo);
int FTaskComplete(TASK *);
void StopJobIfCurrent(struct JOB *pjob);
void SetCurrentJob(struct JOB *pjob);
#define JOB_SEARCH_MAX 256
// The current job is the last one found whose start task is complete and whose end task is not.
void UpdateCurrentJob()
{
    JOB *apjob[JOB_SEARCH_MAX];
    JOB *newJob = 0;
    int count = CploFindSwObjectsByClass(&g_sw, 5, CID_JOB, 0, JOB_SEARCH_MAX, (LO **)apjob);
    for (int index = 0; index < count; index++) {
        JOB *job = apjob[index];
        if (FTaskComplete(job->ptaskStart) && !FTaskComplete(job->ptaskEnd))
            newJob = job;
    }
    if (newJob != g_sw.pjobCurrent) {
        if (g_sw.pjobCurrent != 0)
            StopJobIfCurrent(g_sw.pjobCurrent);
        if (newJob != 0)
            SetCurrentJob(newJob);
    }
}
}
