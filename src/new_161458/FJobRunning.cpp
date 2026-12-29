#include "job.h"
extern "C" {
struct SW;
int FSwLoadBusy(struct SW *psw);
extern char g_sw;
int FJobRunning(JOB *pjob)
{
    if (pjob->disabled == 0) {
        int cause = pjob->cause;
        if (cause == 2)
            return 0;
        if (cause == 3)
            return 0;
        return FSwLoadBusy((SW *)&g_sw) == 0;
    }
    return 0;
}
}
