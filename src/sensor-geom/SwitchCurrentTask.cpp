#include "sly2.h"
#include "job.h"
#include "sw.h"
#include "causescope.h"
extern SW g_sw;
extern "C" s32 FIsCurrentTask(struct TASK *p);
extern "C" void LeaveTaskIfCurrent(struct TASK *task);
extern "C" void SwitchCurrentTask(TASK *task)
{
    if (FIsCurrentTask(task))
        return;
    TASK *old = g_sw.ptaskCurrent;
    if (old != 0) {
        CAUSESCOPE scope(old, task->cause, task->causeArg);
        LeaveTaskIfCurrent(g_sw.ptaskCurrent);
    }
    EnterTask(task);
}
