#include "job.h"
int func_00163430(JOB *pjob)
{
    int v = pjob->ptaskStart->state;
    if (v >= 2) {
        int m = 1;
        int w = pjob->ptaskEnd->state;
        return w > m ? w : m;
    }
    return v;
}
