#include "sly2.h"
#include "job.h"
#include "causescope.h"
extern "C" int FTaskPrerequisitesDone(TASK *);
extern "C" void SetTaskState(TASK *, int);
extern "C" void SwitchCurrentTask(TASK *);
extern "C" void LeaveTaskIfCurrent(TASK *);
void ForceTaskState(TASK *task, int request, int causeArg)
{
    CAUSESCOPE scopeTask(task, task->cause, causeArg);
    CAUSESCOPE scopeJob(task->job, task->cause, causeArg);
    if (request == -1)
        request = 4;
    if (task->state != -1) {
        switch (request) {
        case 4:
            if (task->state == 0 && FTaskPrerequisitesDone(task))
                SetTaskState(task, 1);
            SwitchCurrentTask(task);
            break;
        case 5:
            LeaveTaskIfCurrent(task);
            break;
        case 0: case 1: case 2: case 3:
            SetTaskState(task, request);
            break;
        }
    }
}
