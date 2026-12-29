/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "job.h"
extern SW g_sw;
extern "C" {

void RestartAtTask(TASK *task);

void bevy_jobs_162df8(struct JOB *pjob) {
    if (g_sw.ptaskRestart != 0) {
        RestartAtTask(g_sw.ptaskRestart);
        return;
    }
    RestartAtTask(pjob->ptaskStart);
}
}
