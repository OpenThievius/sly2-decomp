#include "sly2.h"
#include "job.h"
#include "causescope.h"
extern "C" void ForceTaskState(TASK *, int, int);
extern "C" void ForceTaskActive(TASK *task)
{
    CAUSESCOPE scope(task, 4, 0);
    ForceTaskState(task, 1, 0);
    UpdateCurrentJob();
}
