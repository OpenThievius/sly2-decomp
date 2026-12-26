// SPDX-License-Identifier: GPL-3.0-or-later
#include "job.h"
#include "causescope.h"
extern "C" void ApplyTaskState(TASK *, int);
extern "C" void UpdateDependentTaskState(TASK *, int);
extern "C" void SetTaskStateCascade(TASK *task, int state)
{
    if (task->state == state)
        return;
    ApplyTaskState(task, state);
    for (int index = 0; index < task->cdep; index++) {
        TASK *dep = task->adep[index];
        CAUSESCOPE scope(dep, task->cause, task->causeArg);
        UpdateDependentTaskState(dep, task->state);
    }
}
