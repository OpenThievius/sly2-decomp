#include "sly2.h"
#include "job.h"
#include "causescope.h"
extern "C" void ForceTaskState(TASK *, int, int);
extern "C" void ForceTaskLocked(TASK *task)
{
    CAUSESCOPE scope(task, 4, 0);
    ForceTaskState(task, 0, 0);
    UpdateCurrentJob();
}
