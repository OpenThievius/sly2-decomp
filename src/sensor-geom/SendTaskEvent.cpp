// SPDX-License-Identifier: GPL-3.0-or-later
#include "job.h"

extern "C" {
s32 FTaskRunning(TASK *);

void SendTaskEvent(TASK *task, s32 event, s32 argument) {
    s32 *args[2];
    s32 values[2];

    values[0] = event;
    values[1] = argument;
    if (FTaskRunning(task)) {
        args[0] = &values[0];
        args[1] = &values[1];
        task->HandleSpliceEvent(TASKSE_Event, 0, 2, (sptr)args, 0);
    }
}
}
