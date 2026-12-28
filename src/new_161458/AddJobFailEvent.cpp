#include "job.h"
extern "C" void AddJobFailEvent(JOB *job, int event)
{
    int count = job->cevFail;
    if (count < JOB_ENTRY_MAX) {
        job->aevFail[count] = event;
        job->cevFail = count + 1;
    }
}
