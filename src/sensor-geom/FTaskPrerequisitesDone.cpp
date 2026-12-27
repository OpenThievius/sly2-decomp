#include "job.h"
extern "C" int FTaskPrerequisitesDone(TASK *ptask)
{
    int done = 1;
    for (int index = 0; done && index < ptask->cprereq; index++) {
        TASK *prereq = ptask->aprereq[index];
        int state = prereq->state;
        done = 0;
        if (state >= 2 || (state == 1 && prereq->field_0x6C != 0))
            done = 1;
    }
    return done;
}
