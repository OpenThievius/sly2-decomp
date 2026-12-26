#include "sly2.h"
#include "job.h"
#include "sw.h"
#include "causescope.h"
extern SW B_003DD490;
extern "C" int FIsCurrentTask(TASK *);
extern "C" void LeaveTaskIfCurrent(TASK *);
extern "C" void EnterTask(TASK *);
extern "C" void SwitchCurrentTask(TASK *task)
{
    if (FIsCurrentTask(task))
        return;
    TASK *old = B_003DD490.ptaskCurrent;
    if (old != 0) {
        CAUSESCOPE scope(old, task->cause, task->causeArg);
        LeaveTaskIfCurrent(B_003DD490.ptaskCurrent);
    }
    EnterTask(task);
}
