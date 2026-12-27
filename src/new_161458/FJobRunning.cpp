#include "job.h"
extern "C" {
int FSwLoadBusy(void *);
extern char B_003DD490;
int FJobRunning(JOB *pjob)
{
    if (pjob->disabled == 0) {
        int cause = pjob->cause;
        if (cause == 2)
            return 0;
        if (cause == 3)
            return 0;
        return FSwLoadBusy(&B_003DD490) == 0;
    }
    return 0;
}
}
