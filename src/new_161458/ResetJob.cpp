#include "types.h"
#include "job.h"
// SPDX-License-Identifier: GPL-3.0-or-later
extern "C" void SaveTaskVariables(TASK *);
extern "C" void SaveJobVariables(JOB *);
extern "C" void ResetJob(JOB *pjob)
{
    for (TASK *ptask = (TASK *)pjob->sllist.head; ptask != 0; ptask = ptask->ptaskJobNext) {
        ptask->cEnter = 0;
        SaveTaskVariables(ptask);
    }
    pjob->count = 0;
    SaveJobVariables(pjob);
}
