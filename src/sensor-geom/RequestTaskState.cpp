#include "sly2.h"
#include "job.h"
#include "causescope.h"
extern "C" int FTaskPrerequisitesDone(TASK *);
extern "C" void SetTaskState(TASK *, int);
extern "C" void RefuseTaskState(TASK *, int);
extern "C" void SwitchCurrentTask(TASK *);
extern "C" void LeaveTaskIfCurrent(TASK *);
void RequestTaskState(TASK *task, int request, int causeArg)
{
    CAUSESCOPE scopeTask(task, task->cause, causeArg);
    CAUSESCOPE scopeJob(task->job, task->cause, causeArg);
    if (request == -1)
        request = 4;
    int state = task->state;
    if (state != -1) {
        switch (request) {
        case 4:
            switch (state) {
            case 0:
                if (FTaskPrerequisitesDone(task)) {
                    SetTaskState(task, 1);
                    SwitchCurrentTask(task);
                } else
                    RefuseTaskState(task, 4);
                break;
            case 3:
                break;
            default:
                SwitchCurrentTask(task);
            }
            break;
        case 5:
            LeaveTaskIfCurrent(task);
            break;
        case 0: case 1: case 2: case 3: {
            int allowed = request - state == 1;
            switch (state) {
            case 0:
                if (request == 1)
                    allowed = FTaskPrerequisitesDone(task);
                break;
            case 1:
                if (request == 3)
                    allowed = state;
                break;
            case 3:
                goto done;
            }
            if (allowed)
                SetTaskState(task, request);
            else
                RefuseTaskState(task, request);
        }
        }
    }
done:;
}
