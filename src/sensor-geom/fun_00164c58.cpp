#include "sly2.h"
#include "job.h"
#include "causescope.h"
extern "C" void ForceTaskState(TASK *, int, int);
extern "C" void UpdateCurrentJob();
void func_00164C58(TASK *task)
{
    CAUSESCOPE scope(task, 4, 0);
    ForceTaskState(task, 3, 0);
    UpdateCurrentJob();
}
