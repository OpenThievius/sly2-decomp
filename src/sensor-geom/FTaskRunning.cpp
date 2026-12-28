// SPDX-License-Identifier: GPL-3.0-or-later
#include "job.h"

struct SW;
extern "C" {
int FSwLoadBusy(struct SW *psw);
extern SW g_sw;

s32 FTaskRunning(TASK *task) {
    if (task->field_0x50 != 0) {
        return 0;
    }
    s32 cause = task->cause;
    if (cause == 2) {
        return 0;
    }
    if (cause == 3) {
        return 0;
    }
    return FSwLoadBusy(&g_sw) == 0;
}
}
