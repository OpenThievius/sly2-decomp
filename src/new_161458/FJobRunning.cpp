#include "job.h"
extern "C" {
int FSwLoadBusy(void *);
extern char g_sw;
int FJobRunning(JOB *pjob)
{
    if (pjob->disabled == 0) {
        int cause = pjob->cause;
        if (cause == 2)
            return 0;
        if (cause == 3)
            return 0;
        return FSwLoadBusy(&g_sw) == 0;
    }
    return 0;
}
}
