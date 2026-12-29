#include "job.h"
extern "C" void AddJobCompleteEvent(JOB *job, int event)
{
    int count = job->cevComplete;
    if (count < JOB_ENTRY_MAX) {
        job->aevComplete[count] = event;
        job->cevComplete = count + 1;
    }
}
