#include "job.h"
extern "C" int NStateOfJob(JOB *pjob)
{
    int state = pjob->ptaskStart->state;
    if (state >= 2) {
        int stateMin = 1;
        int stateTaskEnd = pjob->ptaskEnd->state;
        return stateTaskEnd > stateMin ? stateTaskEnd : stateMin;
    }
    return state;
}
