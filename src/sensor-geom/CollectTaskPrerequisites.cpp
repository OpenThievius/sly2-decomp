#include "job.h"
extern "C" void CollectTaskPrerequisites(TASK *ptask, int nState, int *pctask, TASK **aptask) __attribute__((weak));
extern "C" void CollectTaskPrerequisites(TASK *ptask, int nState, int *pctask, TASK **aptask)
{
    for (int i = 0; i < ptask->cprereq; i++) {
        TASK *prereq = ptask->aprereq[i];
        int nStatePrereq = nState;
        if (nState == 2) {
            JOB *job = prereq->job;
            if (job == 0 || (job != ptask->job && job->field_0x78 == 0))
                nStatePrereq = 3;
        }
        CollectTaskPrerequisites(prereq, nStatePrereq, pctask, aptask);
    }
    if (ptask->pending == -1 && ptask->state < nState) {
        int ctask = *pctask;
        aptask[ctask] = ptask;
        *pctask = ctask + 1;
        ptask->pending = nState;
    }
}
